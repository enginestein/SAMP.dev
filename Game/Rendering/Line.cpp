#include "Line.hpp"
#include "dx_utils.hpp"
#include <cmath>

Game::Rendering::Line::Line(Renderer *renderer, int x1,int y1,int x2,int y2,int width,D3DCOLOR color, bool bShow)
	: RenderBase(renderer)
{
	setPos(x1,y1,x2,y2);
	setWidth(width);
	setColor(color);
	setShown(bShow);
}

void Game::Rendering::Line::setPos(int x1,int y1,int x2,int y2)
{
	m_X1 = x1, m_X2 = x2;
	m_Y1 = y1, m_Y2 = y2;
}

void Game::Rendering::Line::setWidth(int width)
{
	m_Width = width;
}

void Game::Rendering::Line::setColor(D3DCOLOR color)
{
	m_Color = color;
}

void Game::Rendering::Line::setShown(bool show)
{
	m_bShow = show;
}

void Game::Rendering::Line::draw(IDirect3DDevice9 *pDevice)
{
	if(!m_bShow)
		return;

	float x1 = (float)calculatedXPos(m_X1);
	float y1 = (float)calculatedYPos(m_Y1);
	float x2 = (float)calculatedXPos(m_X2);
	float y2 = (float)calculatedYPos(m_Y2);

	float dx = x2 - x1;
	float dy = y2 - y1;
	float len = sqrtf(dx*dx + dy*dy);
	if (len < 0.001f) return;

	float wx = -dy / len * (m_Width / 2.0f);
	float wy = dx / len * (m_Width / 2.0f);

	struct { float fX, fY, fZ, fRHW; D3DCOLOR dwColor; } v[4] =
	{
		{ x1 - wx, y1 - wy, 0.0f, 0.0f, m_Color },
		{ x1 + wx, y1 + wy, 0.0f, 0.0f, m_Color },
		{ x2 - wx, y2 - wy, 0.0f, 0.0f, m_Color },
		{ x2 + wx, y2 + wy, 0.0f, 0.0f, m_Color },
	};

	pDevice->SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, TRUE);
	Drawing::DrawPrimtive(pDevice, D3DPT_TRIANGLESTRIP, 2, v, sizeof(v[0]), D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
	pDevice->SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, FALSE);
}

void Game::Rendering::Line::reset(IDirect3DDevice9 *pDevice)
{
}

void Game::Rendering::Line::show()
{
	setShown(true);
}

void Game::Rendering::Line::hide()
{
	setShown(false);
}

void Game::Rendering::Line::releaseResourcesForDeletion(IDirect3DDevice9 *pDevice)
{
}

bool Game::Rendering::Line::canBeDeleted()
{
	return true;
}

bool Game::Rendering::Line::loadResource(IDirect3DDevice9 *pDevice)
{
	return true;
}

void Game::Rendering::Line::firstDrawAfterReset(IDirect3DDevice9 *pDevice)
{
}
