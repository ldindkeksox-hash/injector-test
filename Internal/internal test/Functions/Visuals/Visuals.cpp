#include "Visuals.h"

void Visuals::visuals_update( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float health_entity, float armor_entity, uintptr_t cped_address ) {

	if (Box)
		draw_box( world_head, world_foot, game_height, game_width );

	//if (Flags)
		//draw_flags( );

	if (Skeleton)
		draw_skeleton( cped_address );

	if (Vitality) {
		draw_healthbar( world_head, world_foot, game_height, game_width, health_entity );
		draw_armorbar( world_head, world_foot, game_height, game_width, armor_entity );
	}

	if (Snaplines)
		draw_snaplines( world_head );

}

void Visuals::draw_box( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width ) {

	rage::fvector2 top_left     = rage::fvector2( world_foot.x - game_width, world_head.y );
	rage::fvector2 top_right    = rage::fvector2( world_foot.x + game_width, world_head.y );
	rage::fvector2 bottom_left  = rage::fvector2( world_foot.x - game_width, world_foot.y );
	rage::fvector2 bottom_right = rage::fvector2( world_foot.x + game_width, world_foot.y );

	if (!_Engine.on_screen( top_left ) || !_Engine.on_screen( top_right ) ||
		!_Engine.on_screen( bottom_left ) || !_Engine.on_screen( bottom_right )) return;

	ImGui::GetBackgroundDrawList( )->AddRect(
		top_left,
		bottom_right,
		ImColor( 0, 0, 0 ),
		0.0f,
		0,
		1.7f
	);

	ImGui::GetBackgroundDrawList( )->AddRect(
		top_left,
		bottom_right,
		ImColor( 255, 255, 255 ),
		0.0f,
		0,
		0.5f
	);
}

void Visuals::draw_skeleton( uintptr_t cped_address ) {

	struct Bone { eAnimBoneTag start, end; };

	Bone cped_bones[] = {

			{ BONETAG_NECK, BONETAG_L_CLAVICLE		 },			{ BONETAG_NECK, BONETAG_R_CLAVICLE		 },
			{ BONETAG_L_CLAVICLE, BONETAG_L_UPPERARM },			{ BONETAG_R_CLAVICLE, BONETAG_R_UPPERARM },
			{ BONETAG_L_UPPERARM, MH_L_Elbow         },			{ BONETAG_R_UPPERARM, MH_R_Elbow		 },
			{ MH_L_Elbow, BONETAG_L_FOREARM          },			{ MH_R_Elbow, BONETAG_R_FOREARM			 },
			{ BONETAG_L_FOREARM, BONETAG_L_HAND		 },			{ BONETAG_R_FOREARM, BONETAG_R_HAND		 },
			{ BONETAG_NECK, BONETAG_PELVIS           },
			{ BONETAG_PELVIS, BONETAG_L_THIGH        },			{ BONETAG_PELVIS, BONETAG_R_THIGH		 },
			{ BONETAG_L_THIGH, BONETAG_L_CALF        },			{ BONETAG_R_THIGH, BONETAG_R_CALF		 },
			{ BONETAG_L_CALF, BONETAG_L_FOOT         },			{ BONETAG_R_CALF, BONETAG_R_FOOT		 }

	};

	for (const auto& bone : cped_bones) {

		rage::fvector2 position_start = _Engine.BoneViewMatrix( cped_address, bone.start ); if (position_start.x == 0 && position_start.y == 0) continue;
		rage::fvector2 position_end   = _Engine.BoneViewMatrix( cped_address, bone.end   ); if (position_end.x == 0 && position_end.y == 0) continue;

		if (!_Engine.on_screen( position_start ) || !_Engine.on_screen( position_end )) continue;

		ImGui::GetBackgroundDrawList( )->AddLine( position_start, position_end, ImColor( 255, 255, 255 ), 1.5f );

	}

}

// DONT TOUCH EVER AGAIN MATH HORROR :(

void Visuals::draw_healthbar( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float health_entity ) {

	if (health_entity <= 0) return;

	auto& s = GImGui->Style;

	rage::fvector2 top_left = rage::fvector2( world_foot.x - game_width, world_head.y );
	rage::fvector2 top_right = rage::fvector2( world_foot.x + game_width, world_head.y );
	rage::fvector2 bottom_left = rage::fvector2( world_foot.x - game_width, world_foot.y );
	rage::fvector2 bottom_right = rage::fvector2( world_foot.x + game_width, world_foot.y );

	if (!_Engine.on_screen( top_left ) || !_Engine.on_screen( top_right ) ||
		!_Engine.on_screen( bottom_left ) || !_Engine.on_screen( bottom_right )) return;

	float hbox[4] = { 47 / 255.f, 203 / 255.f, 90 / 255.f, 1.f };

	float cur_w = game_width + game_width;
	float W_HEALTH = (cur_w / 100) * health_entity;

	if (health_pos == 4) { // Bottom

		ImGui::GetBackgroundDrawList( )->AddRect(
			ImVec2( world_foot.x - game_width - 1, world_foot.y + 3 - 1 ),
			ImVec2( world_foot.x - game_width + cur_w + 1, world_foot.y + 3 + 2.5f + 1 ),
			ImColor( 0, 0, 0, 255 ),
			2
		);

		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 3 ), ImVec2( world_foot.x - game_width + cur_w, world_foot.y + 3 + 2.5f ), ImColor( hbox[0], hbox[1], hbox[2], 0.3f * s.Alpha ), 2 );
		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 3 ), ImVec2( world_foot.x - game_width + W_HEALTH, world_foot.y + 3 + 2.5f ), ImColor( hbox[0], hbox[1], hbox[2], 200.f ), 2 );
	}

	else if (health_pos == 2) { // Right

		float rH_h = bottom_right.y - top_right.y;
		float rHeight_h = (rH_h / 100) * health_entity;

		ImGui::GetBackgroundDrawList( )->AddRect( 
			ImVec2( top_right.x + 3 - 1.5f, top_right.y - 1 ), 
			ImVec2( top_right.x + 5.5f + 1.5f, bottom_right.y + 1 ),
			ImColor( 0, 0, 0, 255 ), 
			2 
		);

		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 3, top_right.y ), ImVec2( top_right.x + 5.5f, bottom_right.y ), ImColor( hbox[0], hbox[1], hbox[2], 0.3f * s.Alpha ), 2 );
		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 3, bottom_right.y - rHeight_h ), ImVec2( top_right.x + 5.5f, bottom_right.y ), ImColor( hbox[0], hbox[1], hbox[2], 200.f ), 2 );
	}

	else if (health_pos == 1) { // left

		float lH_h = bottom_left.y - top_left.y;
		float lHeight_h = (lH_h / 100) * health_entity;

		ImGui::GetBackgroundDrawList( )->AddRect(
			ImVec2( top_left.x - 5.5f - 1.5f, top_left.y - 1 ),
			ImVec2( top_left.x - 3 + 1.5f, bottom_left.y + 1 ),
			ImColor( 0, 0, 0, 255 ),
			2
		);

		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 5.5f, top_left.y ), ImVec2( top_left.x - 3, bottom_left.y ), ImColor( hbox[0], hbox[1], hbox[2], 0.3f * s.Alpha ), 2 );
		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 5.5f, bottom_left.y - lHeight_h ), ImVec2( top_left.x - 3, bottom_left.y ), ImColor( hbox[0], hbox[1], hbox[2], 200.f ), 2 );
	}

	else if (health_pos == 3) { // top

		float UW_h = top_right.x - top_left.x;
		float UWidth_h = (UW_h / 100) * health_entity;

		ImGui::GetBackgroundDrawList( )->AddRect(
			ImVec2( top_left.x - 1, top_left.y - (3 + 3.5f) - 1 ),
			ImVec2( top_left.x + cur_w + 1, top_left.y - (3 + 3.5f) + 2.5f + 1 ),
			ImColor( 0, 0, 0, 255 ),
			2
		);

		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - (3 + 3.5f) ), ImVec2( top_left.x + cur_w, top_left.y - (3 + 3.5f) + 2.5f ), ImColor( hbox[0], hbox[1], hbox[2], 0.3f * s.Alpha ), 2 );
		ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - (3 + 3) ), ImVec2( top_left.x + UWidth_h, top_left.y - (3 + 3.5f) + 2.5f ), ImColor( hbox[0], hbox[1], hbox[2], 200.f ), 2 );
	}

}

void Visuals::draw_armorbar( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float armor_entity ) {

	if (armor_entity <= 0) return;

	auto& s = GImGui->Style;

	rage::fvector2 top_left = rage::fvector2( world_foot.x - game_width, world_head.y );
	rage::fvector2 top_right = rage::fvector2( world_foot.x + game_width, world_head.y );
	rage::fvector2 bottom_left = rage::fvector2( world_foot.x - game_width, world_foot.y );
	rage::fvector2 bottom_right = rage::fvector2( world_foot.x + game_width, world_foot.y );

	if (!_Engine.on_screen( top_left ) || !_Engine.on_screen( top_right ) ||
		!_Engine.on_screen( bottom_left ) || !_Engine.on_screen( bottom_right )) return;

	float abox[4] = { 47 / 255.f, 128 / 255.f, 203 / 255.f, 1.f };

	float cur_width = game_width + game_width;
	float W_HEALTH = (cur_width / 100) * armor_entity;
	float rect_height = (bottom_right.y - top_right.y) * W_HEALTH;

	if (armor_pos == 4) { // bottom

		if (health_pos == 4) {

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( world_foot.x - game_width - 1, world_foot.y + 8 - 1 ),
				ImVec2( world_foot.x - game_width + cur_width + 1, world_foot.y + 8 + 2.5f + 1 ),
				ImColor( 0, 0, 0, 255 ), 2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 8 ), ImVec2( world_foot.x - game_width + cur_width, world_foot.y + 8 + 2.5f ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 8 ), ImVec2( world_foot.x - game_width + W_HEALTH, world_foot.y + 8 + 2.5f ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );
		}
		else
		{

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( world_foot.x - game_width - 1, world_foot.y + 3 - 1 ),
				ImVec2( world_foot.x - game_width + cur_width + 1, world_foot.y + 3 + 2.5f + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 3 ), ImVec2( world_foot.x - game_width + cur_width, world_foot.y + 3 + 2.5f ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( world_foot.x - game_width, world_foot.y + 3 ), ImVec2( world_foot.x - game_width + W_HEALTH, world_foot.y + 3 + 2.5f ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );

		}

	}

	else if (armor_pos == 2) { // right

		float rH = bottom_right.y - top_right.y;
		float rHeight = (rH / 100) * armor_entity;

		if (health_pos == 2) {

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_right.x + 10.5f - 1.5f, top_right.y - 1 ),
				ImVec2( top_right.x + 13 + 1.5f, bottom_right.y + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 10.5f, top_right.y ), ImVec2( top_right.x + 13, bottom_right.y ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 10.5f, bottom_right.y - rHeight ), ImVec2( top_right.x + 13, bottom_right.y ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );

		}
		else
		{

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_right.x + 3 - 1.5f, top_right.y - 1 ),
				ImVec2( top_right.x + 5.5f + 1.5f, bottom_right.y + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 3, top_right.y ), ImVec2( top_right.x + 5.5f, bottom_right.y ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_right.x + 3, bottom_right.y - rHeight ), ImVec2( top_right.x + 5.5f, bottom_right.y ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );

		}


	}

	else if (armor_pos == 1) { // left

		float lH = bottom_left.y - top_left.y;
		float lHeight = (lH / 100) * armor_entity;

		if (health_pos == 1) {

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_left.x - 13 - 1.5f, top_left.y - 1 ),
				ImVec2( top_left.x - 10.5f + 1.5f, bottom_left.y + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 13, top_left.y ), ImVec2( top_left.x - 10.5f, bottom_left.y ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 13, bottom_left.y - lHeight ), ImVec2( top_left.x - 10.5f, bottom_left.y ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );

		}
		else
		{
			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_left.x - 5.5f - 1.5f, top_left.y - 1 ),
				ImVec2( top_left.x - 3 + 1.5f, bottom_left.y + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 5.5f, top_left.y ), ImVec2( top_left.x - 3, bottom_left.y ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x - 5.5f, bottom_left.y - lHeight ), ImVec2( top_left.x - 3, bottom_left.y ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );
		}

	}

	else if (armor_pos == 3) { // top

		float UW = top_right.x - top_left.x;
		float UWidth = (UW / 100) * armor_entity;

		if (health_pos == 3) {

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_left.x - 1, top_left.y - 12 - 1 ),
				ImVec2( top_left.x + cur_width + 1, top_left.y - 12 + 3 + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - 12 ), ImVec2( top_left.x + cur_width, top_left.y - 12 + 3 ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - 12 ), ImVec2( top_left.x + UWidth, top_left.y - 12 + 3 ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );

		}
		else
		{

			ImGui::GetBackgroundDrawList( )->AddRect(
				ImVec2( top_left.x - 1, top_left.y - (3 + 3.5f) - 1 ),
				ImVec2( top_left.x + cur_width + 1, top_left.y - (3 + 3.5f) + 2.5f + 1 ),
				ImColor( 0, 0, 0, 255 ),
				2
			);

			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - (3 + 3.5f) ), ImVec2( top_left.x + UWidth, top_left.y - (3 + 3.5f) + 2.5f ), ImColor( abox[0], abox[1], abox[2], 0.3f * s.Alpha ), 2 );
			ImGui::GetBackgroundDrawList( )->AddRectFilled( ImVec2( top_left.x, top_left.y - (3 + 3) ), ImVec2( top_left.x + UWidth, top_left.y - (3 + 3.5f) + 2.5f ), ImColor( abox[0], abox[1], abox[2], 200.f ), 2 );
		}
	}

}


void Visuals::draw_snaplines( ImVec2 world_head ) { ImGui::GetBackgroundDrawList( )->AddLine( rage::fvector2( ImGui::GetIO( ).DisplaySize.x / 2, ImGui::GetIO( ).DisplaySize.y / 2 ), world_head, ImColor( 255, 255, 255 ), 0.5f ); }