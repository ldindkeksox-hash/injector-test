#include "Functions.h"

void Functions::cped_loop() {

	if (_Visuals.Enable) { // Add other statements like _xxx.Enable - etc.

		// Stuff that contanstly gotta be looped no statement lol

		for (auto CPed : **Core::gPedPool) {

			if (!CPed.is_valid( ) || !CPed.Localplayer( )->is_valid( ))
				continue;

			auto pos_localplayer = CPed.Localplayer( )->get_position( );
			auto pos_entity      = CPed.get_position( );

			auto health_entity = CPed.get_health( );
			auto armor_entity  = CPed.get_armor( );

			auto distance = sqrtf(
				pow( pos_localplayer.x - pos_entity.x, 2 ) +
				pow( pos_localplayer.y - pos_entity.y, 2 ) +
				pow( pos_localplayer.z - pos_entity.z, 2 )
			);

			// Static

			rage::vector3 static_head = { pos_entity.x, pos_entity.y, pos_entity.z + 0.80f };
			rage::vector3 static_foot = { pos_entity.x, pos_entity.y, pos_entity.z - 0.95f };

			rage::fvector2 world_head = _Engine.ViewMatrix( static_head ); if (world_head.x == 0 && world_head.y == 0) continue;
			rage::fvector2 world_foot = _Engine.ViewMatrix( static_foot ); if (world_foot.x == 0 && world_foot.y == 0) continue;

			auto game_height = world_head.y - world_foot.y;
			auto game_width  = (world_foot.y - world_head.y) / 4.5f;

			// bools -- add other skips etc

			bool skip_visuals = (!_Visuals.draw_localplayer && CPed.get_address( ) == CPed.Localplayer( )->get_address( )) ||
								(!_Visuals.draw_dead && CPed.is_dead( )) ||
					            (distance >= _Visuals.fDistance);

			if (_Visuals.Enable && !skip_visuals)
				_Visuals.visuals_update( world_head, world_foot, game_height, game_width, health_entity, armor_entity, CPed.get_address() );

		}
	}
}