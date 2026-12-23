#include "Frontend.h"

/* you gotta make the ui urself buddy

bool Frontend::Anim( float duration, float fadeTime ) {

	static bool hasRun = false;
	static bool active = false;
	static float startTime = 0.0f;
	static float alpha = 0.0f;

	if (hasRun) {
		return false;
	}

	if (!active) {
		active = true;
		startTime = ImGui::GetTime( );
	}

	float elapsed = ImGui::GetTime( ) - startTime;

	if (elapsed < fadeTime) {
		alpha = (elapsed / fadeTime) * 255.0f;
	}
	else if (elapsed < duration - fadeTime) {
		alpha = 255.0f;
	}
	else if (elapsed < duration) {
		alpha = ((duration - elapsed) / fadeTime) * 255.0f;
	}
	else {
		active = false;
		hasRun = true;
		return true;
	}

	alpha = std::clamp( alpha, 0.0f, 225.0f );

	if (active) {

		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( 0, 0 ), ImGui::GetIO( ).DisplaySize, IM_COL32( 13, 10, 21, (int)alpha ) );

		const float start = static_cast<float>(ImGui::GetTime( )) * 5.5f;
		const float angle_offset = IM_PI / 80;
		const float th = 5.0f / 80;

		ImVec2 centre = ImGui::GetMainViewport( )->GetCenter( ); // Ensure it's centered

		for (size_t i = 0; i < 80; i++) {
			const float a = start + (i * angle_offset);
			const float a1 = start + ((i + 1) * angle_offset);
			ImGui::GetBackgroundDrawList( )->AddLine(
				ImVec2( centre.x + ImCos( a ) * 60, centre.y + ImSin( a ) * 60 ),
				ImVec2( centre.x + ImCos( a1 ) * 60, centre.y + ImSin( a1 ) * 60 ),
				ImColor( 95, 49, 135, (int)alpha ),
				th * i
			);
		}
	}

	return false;

}

void Frontend::uWeapon( ) {

	//Weapon
	ui::add_page( 0, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Weapon Modifiers" ).c_str( ) );
			{
				//No recoil / No Spread, Infinite Ammo, Hitmarkers, 
			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Aim Helper" ).c_str( ) );
			{
				//Custom Crosshairs
			}
			ui::end_child( );
		}
		ImGui::EndGroup( );
		} );
}

void Frontend::uVisuals( ) {

	//Visuals
	ui::add_page( 1, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Visuals" ).c_str( ) );
			{
				ImGui::Checkbox( _xor_( "Enable" ).c_str( ), &_Visuals.Enable );
				ImGui::Checkbox( _xor_( "Enable Vitality" ).c_str( ), &_Visuals.Vitality );
				ImGui::Checkbox( _xor_( "Enable Markers" ).c_str( ), &_Visuals.Flags );
				ImGui::Checkbox( _xor_( "Enable Skelets" ).c_str( ), &_Visuals.Skeleton, 0 ); // -- Add Color
				ImGui::Checkbox( _xor_( "Enable Boxes" ).c_str( ), &_Visuals.Box, 0 ); // -- Add Color

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Settings" ).c_str( ) );
			{
				ImGui::Checkbox( _xor_( "Draw Localplayer" ).c_str( ), &_Visuals.draw_localplayer );
				ImGui::Checkbox( _xor_( "Draw Friends" ).c_str( ), &_Visuals.draw_friends, 0 ); // -- Add Color
				ImGui::Checkbox( _xor_( "Draw Dead" ).c_str( ), &_Visuals.draw_dead );
				ImGui::SliderInt( _xor_( "Distance" ).c_str( ), &_Visuals.fDistance, 10, 750, "%dm" );

			}
			ui::end_child( );
		}
		ImGui::EndGroup( );
		} );

	//Visuals Vehicle
	ui::add_page( 1, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Vehicle" ).c_str( ) );
			{

			/*	ImGui::Checkbox( _xor_( "Enable" ).c_str( ), &Variables::Visuals::Vehicle::Enable );
				ImGui::Checkbox( _xor_( "Enable Points" ).c_str( ), &Variables::Visuals::Vehicle::Dots );
				ImGui::Checkbox( _xor_( "Enable Names" ).c_str( ), &Variables::Visuals::Vehicle::Names );
				ImGui::Checkbox( _xor_( "Enable Snaplines" ).c_str( ), &Variables::Visuals::Vehicle::Snaplines );

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Settings" ).c_str( ) );
			{

				/*ImGui::SliderInt( _xor_( "Distance" ).c_str( ), &Variables::Visuals::Vehicle::distance, 10, 750, "%dm" );
			}
			ui::end_child( );
		}
		ImGui::EndGroup( );
		} );

}

void Frontend::uPlayer( ) {

	//player
	ui::add_page( 2, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Noclip" ).c_str( ) );
			{
				/*ImGui::Checkbox( _xor_( "Enable Noclip" ).c_str( ), &Variables::Player::Noclip );
				ImGui::SliderInt( _xor_( "Noclip Speed" ).c_str( ), &Variables::Player::noclip_speed, 1, 5, "%dx" );

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Vitaly" ).c_str( ) );
			{

			/*	ImGui::Checkbox( _xor_( "Enable Healthkey" ).c_str( ), &Variables::Player::Healthkey, &Variables::Player::h_key );
				ImGui::Checkbox( _xor_( "Enable Armorkey" ).c_str( ), &Variables::Player::Armorkey, &Variables::Player::a_key );
				ImGui::SliderInt( _xor_( "Health" ).c_str( ), &Variables::Player::health, 100, 200, "%dHP" );
				ImGui::SliderInt( _xor_( "Armor" ).c_str( ), &Variables::Player::armor, 100, 200, "%dAP" );

			}
			ui::end_child( );

			ImGui::SameLine( );
			ImGui::Spacing( );

			ImGui::SetCursorPosY( ImGui::GetCursorPosY( ) - 85 );

			ui::begin_child( _xor_( "Godmode" ).c_str( ) );
			{
				/*ImGui::Checkbox( _xor_( "Enable Godmode" ).c_str( ), &Variables::Player::godmode );
				ImGui::Checkbox( _xor_( "Enable Semi Godmode" ).c_str( ), &Variables::Player::semigodmode );

			}
			ui::end_child( );

			ImGui::SameLine( );

			ImGui::SetCursorPosY( ImGui::GetCursorPosY( ) + 80 );
			ui::begin_child( _xor_( "Additional" ).c_str( ) );
			{
				/*ImGui::Checkbox( _xor_( "Enable Fastrun" ).c_str( ), &Variables::Player::Fastrun );
				ImGui::Checkbox( _xor_( "Enable Fastswim" ).c_str( ), &Variables::Player::Fastswim );
				ImGui::Checkbox( _xor_( "Enable Custom Fov" ).c_str( ), &Variables::Player::Customfov );
				ImGui::SliderInt( _xor_( "Fov" ).c_str( ), &Variables::Player::fov, 0, 150, "%darc" );
			}
			ui::end_child( );

		}
		ImGui::EndGroup( );
		} );

	ui::add_page( 2, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Other Player" ).c_str( ) );
			{
				if (ImGui::Button( _xor_( "Freeze" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}


				ImGui::SameLine( );

				if (ImGui::Button( _xor_( "Un-Freeze" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {


				}

				if (ImGui::Button( _xor_( "TP to Player" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {


				}
			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Information" ).c_str( ) );
			{

			}
			ui::end_child( );

		}
		ImGui::EndGroup( );
		} );
}

void Frontend::uVehicle( ) {

	ui::add_page( 3, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Vehicle" ).c_str( ) );
			{
				/*ImGui::Checkbox( _xor_( "Enable Speed" ).c_str( ), &Variables::Vehicle::Customspeed );
				ImGui::SliderInt( _xor_( "Speed Multiplier" ).c_str( ), &Variables::Vehicle::Speed, 1, 10, "%dx" );

				if (ImGui::Button( _xor_( "Repair Vehicle" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}

				ImGui::SameLine( );

				if (ImGui::Button( _xor_( "Kill Vehicle" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Settings" ).c_str( ) );
			{

				if (ImGui::Button( _xor_( "Unlock Nearest Vehicle" ).c_str( ), ImVec2( 150.5, 32.5 ) )) {


				}


			}
			ui::end_child( );

		}
		ImGui::EndGroup( );
		} );

	//Vehicle
	ui::add_page( 3, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Vehicle" ).c_str( ) );
			{
				if (ImGui::Button( _xor_( "TP to Vehicle" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}

				if (ImGui::Button( _xor_( "Repair Vehicle" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}

				ImGui::SameLine( );

				if (ImGui::Button( _xor_( "Kill Vehicle" ).c_str( ), ImVec2( 100.5, 32.5 ) )) {

				}

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Information" ).c_str( ) );
			{


			}
			ui::end_child( );

		}
		ImGui::EndGroup( );
		} );
}

void Frontend::gSettings( ) {

	//misc
	ui::add_page( 4, []( ) {
		ImGui::BeginGroup( );
		{
			ui::begin_child( _xor_( "Settings" ).c_str( ) );
			{

				//ImGui::Checkbox( _xor_("Enable Streamproof").c_str( ), &Streamproof );


				if (ImGui::Button( _xor_( "Unload" ).c_str( ), ImVec2( 52.5, 32.5 ) )) {

					ImGui_ImplDX11_Shutdown( );
					ImGui_ImplWin32_Shutdown( );

					ImGui::DestroyContext( );

				}

			}
			ui::end_child( );

			ImGui::SameLine( );

			ui::begin_child( _xor_( "Config" ).c_str( ) );
			{

				if (ImGui::Button( _xor_( "Load" ).c_str( ), ImVec2( 52.5, 32.5 ) )) {

				}

				ImGui::SameLine( );

				if (ImGui::Button( _xor_( "Save" ).c_str( ), ImVec2( 52.5, 32.5 ) )) {

				}

			}
			ui::end_child( );

		}
		ImGui::EndGroup( );
		} );

}

void Frontend::Pages( ) {

	uWeapon( );
	uVisuals( );
	uPlayer( );
	uVehicle( );

	gSettings( );

}

void Frontend::Init( ) {

	if (once) {
		ImGui::SetNextWindowPos( ImVec2( ImGui::GetIO( ).DisplaySize.x * 0.5f, ImGui::GetIO( ).DisplaySize.y * 0.5f ), ImGuiCond_Always, ImVec2( 0.5f, 0.5f ) );
		once = false;
	}

	ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, { 0, 0 } );
	ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 5 );
	ImGui::Begin( _xor_( "UI" ).c_str( ), 0, ImGuiWindowFlags_NoDecoration );
	{
		ImGui::PopStyleVar( );
		ImGui::SetWindowSize( ui::size );

		ImGui::PushStyleVar( ImGuiStyleVar_ChildRounding, 5 );
		ImGui::BeginChild( _xor_( "header" ).c_str( ), { 0, 50 }, 0, ImGuiWindowFlags_NoBackground );
		{
			ImGui::GetWindowDrawList( )->AddRectFilled( ImGui::GetWindowPos( ), ImGui::GetWindowPos( ) + ImGui::GetWindowSize( ), ImGui::GetColorU32( ImGuiCol_ChildBg ), GImGui->Style.ChildRounding, ImDrawFlags_RoundCornersTop );

			ImGui::PushStyleColor( ImGuiCol_ChildBg, ImGui::GetColorU32( ImGuiCol_ChildBg ) );
			ImGui::BeginChild( _xor_( "logo" ).c_str( ), { 50, 50 } );
			{
				ImGui::GetWindowDrawList( )->AddRectFilled( ImGui::GetWindowPos( ), ImGui::GetWindowPos( ) + ImGui::GetWindowSize( ), ImGui::GetColorU32( ImGuiCol_ChildBg ), GImGui->Style.ChildRounding, ImDrawFlags_RoundCornersTopLeft );

				ImGui::PopStyleColor( );

				ImGui::GetWindowDrawList( )->AddImage( DirectX::logo, ImGui::GetWindowPos( ) + ImGui::GetWindowSize( ) / 2 - 10, ImGui::GetWindowPos( ) + ImGui::GetWindowSize( ) / 2 + 10, { 0, 0 }, { 1, 1 } );
			}
			ImGui::EndChild( );

			ImGui::SetCursorPos( { 50 + ImGui::GetWindowHeight( ) / 2 - GImGui->FontSize / 2 - 9, ImGui::GetWindowHeight( ) / 2 - GImGui->FontSize / 2 - 9 } );
			ImGui::BeginGroup( );
			{
				for (int i = 0; i < ui::tabs.size( ); ++i) {
					ui::tab( i );
					ImGui::SameLine( 0, 10 );
				}
			}
			ImGui::EndGroup( );
		}
		ImGui::EndChild( );
		ImGui::PopStyleVar( );

		ImGui::SetCursorPos( { 0, 51 } );
		ImGui::PushStyleVar( ImGuiStyleVar_Alpha, ui::content_anim );
		ImGui::BeginChild( _xor_( "main" ).c_str( ), { 0, -1 }, 0, ImGuiWindowFlags_NoBackground );
		{
			if (ui::tabs[ui::cur_page].m_subtabs.size( ) > 0) {
				ImGui::SetCursorPos( { 20, 20 } );
				ImGui::BeginGroup( );
				{
					for (int i = 0; i < ui::tabs[ui::cur_page].m_subtabs.size( ); ++i) {
						ui::subtab( i );
						ImGui::SameLine( 0, 10 );
					}
				}
				ImGui::EndGroup( );
			}

			ImGui::SetCursorPosX( 0 );
			ImGui::PushStyleVar( ImGuiStyleVar_Alpha, ui::content_anim * ui::content_anim2 );
			ImGui::BeginChild( _xor_( "main-1" ).c_str( ), { 0, -1 }, 0, ImGuiWindowFlags_NoBackground );
			{
				ImGui::SetCursorPos( { 20, 0 } );
				ImGui::BeginGroup( );
				{
					ui::render_page( );

					if (ImGui::GetCurrentWindow( )->ContentSize.y > ImGui::GetWindowHeight( )) ImGui::Dummy( { 0, 20 - GImGui->Style.ItemSpacing.y } );
				}
				ImGui::EndGroup( );
			}
			ImGui::EndChild( );
			ImGui::PopStyleVar( );
		}
		ImGui::EndChild( );
		ImGui::PopStyleVar( );
	}
	ImGui::End( );
	ImGui::PushStyleVar( ImGuiStyleVar_Alpha, ui::content_anim );

	ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 5 );

	if (ui::cur_page == 1) {
		esp_preview::window( );
	}

	//Player List
	if (ui::cur_page == 0 || ui::cur_page == 2) {
		pList( );
	}

	//Vehicle
	if (ui::cur_page == 3) {
	}

	ImGui::PopStyleVar( 2 );

}


void Frontend::pList( ) {

	ImGui::Begin( _xor_( "Friends / Playerlist" ).c_str( ), 0, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove );
	{

		ImGui::SetWindowSize( { 200, ui::size.y } );
		ImGui::SetWindowPos( { ImGui::FindWindowByName( _xor_( "UI" ).c_str( ) )->Pos.x + ImGui::FindWindowByName( _xor_( "UI" ).c_str( ) )->Size.x + 20, ImGui::FindWindowByName( _xor_( "UI" ).c_str( ) )->Pos.y } );

		ImGui::SetCursorPos( { 20, 20 } );
		ImGui::TextDisabled( _xor_( "Friends / Playerlist" ).c_str( ) );

		ImGui::PushStyleVar( ImGuiStyleVar_ItemSpacing, { 0, 0 } );

		ImGui::BeginChild( _xor_( "list" ).c_str( ), { 0, ImGui::GetWindowHeight( ) - (ImGui::GetCurrentWindow( )->DC.CursorPos.y - ImGui::GetWindowPos( ).y) - 40 - ImGui::GetFrameHeight( ) }, 0, ImGuiWindowFlags_NoBackground );

		ImGui::EndChild( );

		ImGui::PopStyleVar( );

		ImGui::SetCursorPos( { 20, ImGui::GetWindowHeight( ) - 20 - ImGui::GetFrameHeight( ) } );


	}
	ImGui::End( );


}

*/