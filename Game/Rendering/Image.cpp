#include "Image.hpp"
#include "dx_utils.hpp"
#include <WICTextureLoader.h>

Game::Rendering::Image::Image(Renderer *renderer, const std::string& file_path, int x, int y, int rotation, int align, bool bShow)
	: RenderBase(renderer), m_pSprite(nullptr), m_pTexture(nullptr)
{
	setFilePath(file_path);
	setPos(x, y);
	setRotation(rotation);
	setAlign(align);
	setShown(bShow);
}

void Game::Rendering::Image::setFilePath(const std::string & path)
{
	m_filePath = path;
}

void Game::Rendering::Image::setPos(int x, int y)
{
	m_x = x, m_y = y;
}

void Game::Rendering::Image::setRotation(int rotation)
{
	m_rotation = rotation;
}

void Game::Rendering::Image::setAlign(int align)
{
	m_align = align;
}

void Game::Rendering::Image::setShown(bool show)
{
	m_bShow = show;
}

bool Game::Rendering::Image::updateImage(const std::string& file_path, int x, int y, int rotation, int align, bool bShow)
{
	setFilePath(file_path);
	setPos(x, y);
	setRotation(rotation);
	setAlign(align);
	setShown(bShow);

	changeResource();

	return true;
}

void Game::Rendering::Image::draw(IDirect3DDevice9 *pDevice)
{
	if(!m_bShow)
		return;

	int x = calculatedXPos(m_x);
	int y = calculatedYPos(m_y);

	if(m_pTexture && m_pSprite)
		Drawing::DrawSprite(m_pSprite, m_pTexture, x, y, m_rotation, m_align);
}

void Game::Rendering::Image::reset(IDirect3DDevice9 *pDevice)
{
	if(m_pSprite)
	{
		delete m_pSprite;
		m_pSprite = new DirectX::SpriteBatch(pDevice);
	}
}


void Game::Rendering::Image::show()
{
	setShown(true);
}

void Game::Rendering::Image::hide()
{
	setShown(false);
}


void Game::Rendering::Image::releaseResourcesForDeletion(IDirect3DDevice9 *pDevice)
{
	delete m_pSprite;
	m_pSprite = nullptr;

	if(m_pTexture)
	{
		m_pTexture->Release();
		m_pTexture = NULL;
	}
}

bool Game::Rendering::Image::canBeDeleted()
{
	return (m_pTexture == NULL && m_pSprite == nullptr);
}

bool Game::Rendering::Image::loadResource(IDirect3DDevice9 *pDevice)
{
	delete m_pSprite;
	m_pSprite = nullptr;

	if(m_pTexture)
	{
		m_pTexture->Release();
		m_pTexture = NULL;
	}

	std::wstring wpath(m_filePath.begin(), m_filePath.end());
	DirectX::CreateWICTextureFromFile(pDevice, wpath.c_str(), nullptr, &m_pTexture);
	m_pSprite = new DirectX::SpriteBatch(pDevice);

	return (m_pTexture != NULL && m_pSprite != nullptr);
}

void Game::Rendering::Image::firstDrawAfterReset(IDirect3DDevice9 *pDevice)
{

}
