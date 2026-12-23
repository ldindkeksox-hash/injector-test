#pragma once

#include "Includes.h"

class Visuals : public Singleton<Visuals>
{

public:

	// Variables

	bool Enable    = false,
		 Box       = false,
		 Skeleton  = false,
		 Snaplines = false,
		 Vitality  = false,
		 Flags     = false;

	// Flags

	bool draw_localplayer = false,
		 draw_friends     = false,
		 draw_dead        = false,
		 draw_peds        = false;

	int fDistance  = 750,
		armor_pos  = 0,
		health_pos = 0;

	// Updater

	void visuals_update( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float health_entity, float armor_entity, uintptr_t cped_address ); // IDFK WHY BUT I CANT USE rage::fvector2 as statement lol else errors :/
	// Functions

private:

	void draw_box( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width );
	//void draw_flags( );
	void draw_skeleton( uintptr_t cped_address );
	void draw_armorbar( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float armor_entity );
	void draw_healthbar( ImVec2 world_head, ImVec2 world_foot, float game_height, float game_width, float health_entity );
	void draw_snaplines( ImVec2 world_head );

};

inline Visuals& _Visuals = Visuals::Get( );