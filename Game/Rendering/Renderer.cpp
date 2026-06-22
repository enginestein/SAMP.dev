#include "Renderer.hpp"
#include "RenderBase.hpp"
#include <algorithm>
#include <chrono>

Game::Rendering::Renderer::RenderObjects	Game::Rendering::Renderer::_renderObjects;
std::recursive_mutex Game::Rendering::Renderer::_mtx;

int Game::Rendering::Renderer::add(SharedRenderObject Object)
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	int id = _nextId++;

	_renderObjects[id] = Object;

	return id;
}

bool Game::Rendering::Renderer::remove(int id)
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	auto ptr = get(id);
	if (!ptr)
		return false;

	return ptr->_isMarkedForDeletion = true;
}

std::shared_ptr<Game::Rendering::RenderBase> Game::Rendering::Renderer::get(int id)
{
	if (_renderObjects.empty())
		return nullptr;

	if (_renderObjects.find(id) == _renderObjects.end())
		return nullptr;

	if (_renderObjects[id]->_isMarkedForDeletion)
		return nullptr;

	return _renderObjects[id];
}

void Game::Rendering::Renderer::draw(IDirect3DDevice9 *pDevice)
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	
	{
		static DWORD dwFrames = 0;
		static std::chrono::steady_clock::time_point TimeLast = std::chrono::steady_clock::now();
		static DWORD dwElapsedTime = 0;
	
		dwFrames++;
		auto TimeNow = std::chrono::steady_clock::now();
		dwElapsedTime = (DWORD)std::chrono::duration_cast<std::chrono::milliseconds>(TimeNow - TimeLast).count() & 0xFFFFFFFF;
	
		if (dwElapsedTime >= 500)
		{
			float fFPS = (((float) dwFrames) * 1000.0f) / ((float) dwElapsedTime);
			_frameRate = (int) fFPS;
			dwFrames = 0;
			TimeLast = TimeNow;
		}
	}

	
	{
		D3DVIEWPORT9 viewPort;
		pDevice->GetViewport(&viewPort);

		_width = viewPort.Width;
		_height = viewPort.Height;
	}

	if(_renderObjects.empty())
		return;

	
	std::erase_if(_renderObjects, [&](const auto& pair) -> bool
	{
		const auto& obj = pair.second;
		if (obj->_isMarkedForDeletion)
		{
			obj->releaseResourcesForDeletion(pDevice);
			return obj->canBeDeleted();
		}

		return false;
	});


	
	std::vector<SharedRenderObject> sortedObjects;
	for (auto it = _renderObjects.begin(); it != _renderObjects.end(); it++)
		sortedObjects.push_back(it->second);

	
	std::sort(sortedObjects.begin(), sortedObjects.end(), [](SharedRenderObject& i, SharedRenderObject& j){
		return i->priority() < j->priority();
	});

	
	for (auto& i : sortedObjects)
	{
		if(i->_hasToBeInitialised)
		{
			if(!i->loadResource(pDevice))
				continue;

			i->_hasToBeInitialised = false;
		}

		if(i->_firstDrawAfterReset)
		{
			i->firstDrawAfterReset(pDevice);
			i->_firstDrawAfterReset = false;
		}

		if(i->_resourceChanged)
		{
			i->releaseResourcesForDeletion(pDevice);
			if(!i->loadResource(pDevice))
				continue;

			i->_resourceChanged = false;
		}

		i->draw(pDevice);
	}
}

void Game::Rendering::Renderer::reset(IDirect3DDevice9 *pDevice)
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	if(_renderObjects.empty())
		return;
	
	for(auto it = _renderObjects.begin(); it != _renderObjects.end(); it ++)
	{
		it->second->reset(pDevice);
		it->second->_firstDrawAfterReset = true;
	}
}

void Game::Rendering::Renderer::showAll()
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	if(_renderObjects.empty())
		return;

	for(auto it = _renderObjects.begin(); it != _renderObjects.end();it ++)
	{
		if(it->second->_isMarkedForDeletion)
			continue;

		it->second->show();
	}
}

void Game::Rendering::Renderer::hideAll()
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	if(_renderObjects.empty())
		return;

	for(auto it = _renderObjects.begin(); it != _renderObjects.end();it ++)
	{
		if(it->second->_isMarkedForDeletion)
			continue;

		it->second->hide();
	}
}

void Game::Rendering::Renderer::destroyAll()
{
	std::lock_guard<std::recursive_mutex> l(_mtx);

	if(_renderObjects.empty())
		return;

	for(auto it = _renderObjects.begin(); it != _renderObjects.end(); it ++)
		it->second->_isMarkedForDeletion = true;
}

int Game::Rendering::Renderer::frameRate() const
{
	return _frameRate;
}

int Game::Rendering::Renderer::screenWidth() const
{
	return _width;
}

int Game::Rendering::Renderer::screenHeight() const
{
	return _height;
}

std::recursive_mutex& Game::Rendering::Renderer::renderMutex()
{
	return _mtx;
}

Game::Rendering::Renderer& Game::Rendering::Renderer::sharedRenderer()
{
	static Renderer render;
	return render;
}

Game::Rendering::Renderer::Renderer()
{

}
