#include "Backend.h"

void Backend::LoadImGui( ) {

	ImGui::CreateContext( );

	// pre load pages (also stripped)
	//_Frontend.Pages( );

	// imgui styles also stripped .) 
	//ui::styles( );

	ImGuiIO& io = ImGui::GetIO( );
	io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;

	auto config = ImFontConfig( );

	config.FontDataOwnedByAtlas = false;
	config.PixelSnapH = true;

	// stripped because i removed my ui
	//io.Fonts->AddFontFromMemoryTTF( (void*)font, sizeof( font ), 15, &config );
	//io.Fonts->AddFontFromMemoryTTF( (void*)font, sizeof( font ), 12, &config );

	//io.Fonts->Build( );

	ImGui_ImplWin32_Init( hWnd );
	ImGui_ImplDX11_Init( DirectX::pDevice, DirectX::pContext );
}

void Backend::DrawImGui( ) {

	ImGui_ImplDX11_NewFrame( );
	ImGui_ImplWin32_NewFrame( );

	ImGui::NewFrame( );

	// -- Draw ImGui

	// make that urself buddy
	//if (bOpenMenu) { _Frontend.Init( ); }

	// -- Animations

	{
		// make that also urself buddy
		//ImTricks::NotifyManager::HandleNotifies( );
		//ui::handle_alpha_anim( );

		//if (_Frontend.Anim( 2.0f, 0.5f )) { bOpenMenu = true; }

	}


	{

		_Functions.cped_loop( );

	}

	ImGui::EndFrame( );
	ImGui::Render( );

	DirectX::pContext->OMSetRenderTargets( 1, &DirectX::pRenderTargetView, NULL );
	ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData( ) );
}

void Backend::UnloadImGui( ) {

	ImGui_ImplDX11_Shutdown( );
	ImGui_ImplWin32_Shutdown( );
	ImGui::DestroyContext( );

}