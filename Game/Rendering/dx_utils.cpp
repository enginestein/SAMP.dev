#include "dx_utils.hpp"
#include <SpriteBatch.h>


struct stVertex
{
	float fX, fY, fZ, fRHW;
	D3DCOLOR dwColor;
};

void Game::Rendering::Drawing::DrawBox(float x, float y, float w, float h, DWORD color, LPDIRECT3DDEVICE9 pDevice)
{
	stVertex q[4];

	q[0].dwColor = q[1].dwColor = q[2].dwColor = q[3].dwColor = color;

	q[0].fZ = q[1].fZ = q[2].fZ = q[3].fZ = 0;
	q[0].fRHW = q[1].fRHW = q[2].fRHW = q[3].fRHW = 0;

	q[0].fX = q[2].fX = x;
	q[0].fY = q[1].fY = y;
	q[1].fX = q[3].fX = x + w;
	q[2].fY = q[3].fY = y + h;

	Game::Rendering::Drawing::DrawPrimtive(pDevice, D3DPT_TRIANGLESTRIP, 2, q, sizeof(stVertex));
}

void Game::Rendering::Drawing::DrawRectangular(float X, float Y, float Width, float Height, float Thickness, D3DCOLOR Color, LPDIRECT3DDEVICE9 pDev)
{
	Game::Rendering::Drawing::DrawBox(X, Y + Height - Thickness, Width, Thickness, Color, pDev);
	Game::Rendering::Drawing::DrawBox(X, Y, Thickness, Height, Color, pDev);
	Game::Rendering::Drawing::DrawBox(X, Y, Width, Thickness, Color, pDev);
	Game::Rendering::Drawing::DrawBox(X + Width - Thickness, Y, Thickness, Height, Color, pDev);
}

void Game::Rendering::Drawing::DrawPrimtive(LPDIRECT3DDEVICE9 pDevice, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride, DWORD FVF)
{
	DWORD dwOldFVF;
	LPDIRECT3DPIXELSHADER9 ppixelShader;
	LPDIRECT3DBASETEXTURE9 ppTexture;

	pDevice->GetFVF(&dwOldFVF);
	pDevice->GetPixelShader(&ppixelShader);
	pDevice->GetTexture(0, &ppTexture);

	pDevice->SetPixelShader(NULL);
	pDevice->SetTexture(0, NULL);
	pDevice->SetFVF(FVF);

	pDevice->DrawPrimitiveUP(PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride);

	pDevice->SetPixelShader(ppixelShader);
	pDevice->SetTexture(0, ppTexture);
	pDevice->SetFVF(dwOldFVF);
}

void Game::Rendering::Drawing::DrawSprite(DirectX::SpriteBatch* SpriteBatch, LPDIRECT3DTEXTURE9 TextureInterface, int PosX, int PosY, int Rotation, int Align)
{
	if (SpriteBatch == NULL || TextureInterface == NULL)
		return;

	D3DSURFACE_DESC desc;
	TextureInterface->GetLevelDesc(0, &desc);

	DirectX::XMFLOAT2 position((float)PosX, (float)PosY);
	DirectX::XMFLOAT2 origin(0, 0);

	if (Align == 1)
	{
		origin.x = (float)desc.Width / 2.0f;
		origin.y = (float)desc.Height / 2.0f;
	}

	SpriteBatch->Begin();
	SpriteBatch->Draw(TextureInterface, position, nullptr, DirectX::Colors::White, (float)Rotation, origin, DirectX::XMFLOAT2(1, 1), DirectX::SpriteEffects_None, 0.0f);
	SpriteBatch->End();
}
