#include "Includes.h"

#include "Backend.h"
#include "Hook.h"

OriginalFnPresent originalPresent;
OriginalFnPresent hookedPresent;

static bool init = false;

LRESULT CALLBACK WndProc( int nCode, WPARAM wParam, LPARAM lParam ) {
	MSG* msg = (MSG*)lParam;

	if (nCode >= 0 && wParam == PM_REMOVE)
		if (ImGui_ImplWin32_WndProcHandler( msg->hwnd, msg->message, msg->wParam, msg->lParam ))
			return 0;

	return CallNextHookEx( (HHOOK)bBackend.WndProc, nCode, msg->wParam, msg->lParam );
}

HRESULT __stdcall PresentHook( IDXGISwapChain* pointerSwapChain, UINT sync, UINT flags )
{

	if (!init) {
		if (SUCCEEDED( pointerSwapChain->GetDevice( __uuidof(ID3D11Device), (void**)&DirectX::pDevice ) ))
		{
			DXGI_SWAP_CHAIN_DESC SwapchainDescription;
			ID3D11Texture2D* pBackBuffer;

			DirectX::pDevice->GetImmediateContext( &DirectX::pContext );
			pointerSwapChain->GetDesc( &SwapchainDescription );
			bBackend.hWnd = SwapchainDescription.OutputWindow;

			pointerSwapChain->GetBuffer( 0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer );
			if (pBackBuffer != nullptr) DirectX::pDevice->CreateRenderTargetView( pBackBuffer, NULL, &DirectX::pRenderTargetView );
			pBackBuffer->Release( );

			bBackend.WndProc = (WNDPROC)SetWindowsHookExA( WH_GETMESSAGE, WndProc, nullptr, GetCurrentThreadId( ) );

			bBackend.LoadImGui( );

			init = true;
		}
		else
			return originalPresent( pointerSwapChain, sync, flags );
	}

	if (GetAsyncKeyState( VK_F3 ) & 1)
		bBackend.bOpenMenu = !bBackend.bOpenMenu;

	// Focus ?

	if (bBackend.bOpenMenu)
		_Engine.SetGameMouseFocus( true );
	else 
		_Engine.SetGameMouseFocus( false );

	ImGui::GetIO( ).WantCaptureKeyboard = bBackend.bOpenMenu;
	ImGui::GetIO( ).WantCaptureMouse    = bBackend.bOpenMenu;
	ImGui::GetIO( ).MouseDrawCursor     = bBackend.bOpenMenu;

	bBackend.DrawImGui( );

	return originalPresent( pointerSwapChain, sync, flags );
}

BOOL APIENTRY DllMain( HMODULE hModule, DWORD  dwReason, LPVOID lpReserved )
{
	UNREFERENCED_PARAMETER( lpReserved );

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls( hModule );

		std::thread( []( ) // Adhesive is retarded lmao - 
		{
			while (GetModuleHandleA( "XAudio2_9.dll" ) == nullptr) {		
				std::this_thread::sleep_for( std::chrono::seconds( 1 ) );
			}

			std::this_thread::sleep_for( std::chrono::seconds( 5 ) );

			Core::Present( );
			Core::Pools( );
			Core::Init( );

			Core::Offsets( );

			Steam::_Hook( (__int64)PresentHook, (__int64*)&originalPresent );

		 } ).detach( );

	}

	return 1;
}