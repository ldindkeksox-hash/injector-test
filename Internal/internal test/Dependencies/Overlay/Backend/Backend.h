#pragma once

#include "Includes.h"

class Backend : public Singleton<Backend>
{
public:

	// ImGui

	void LoadImGui( );
	void DrawImGui( );
	void UnloadImGui( );


	WNDPROC WndProc;
	HWND hWnd { 0 };

	bool bOpenMenu = false;

};

inline Backend& bBackend = Backend::Get();

namespace DirectX
{
	inline ID3D11Device* pDevice{ 0 };
	inline ID3D11DeviceContext* pContext{ 0 };
	inline ID3D11RenderTargetView* pRenderTargetView{ 0 };

	inline ID3D11ShaderResourceView* logo = nullptr;
}