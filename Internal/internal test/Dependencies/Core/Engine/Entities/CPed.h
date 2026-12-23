#pragma once

#include "Engine.h"

namespace rage { class vector2; class vector3; }

class CPed {

private:
	uintptr_t m_address;

public:

	CPed( ) : m_address( 0 ) {}
	explicit CPed( uintptr_t address ) : m_address( address ) {}

	// Validate and Return

	uintptr_t get_address( ) const { return m_address; }
	bool is_valid( ) const { return m_address != 0; }

	// Position

	rage::vector3 get_position( ) const;
	void set_position( rage::vector3& ) const;

	// Health and Armor

	float get_health( ) const;
	float set_health( float ) const;
	float get_mhealth( ) const;

    bool is_dead( ) const;

	float get_armor( ) const;
	float set_armor( float ) const;

	// Pointers

	class CWeapon {

	private:
		uintptr_t m_address;

	public:

		CWeapon( ) : m_address( 0 ) {};
		explicit CWeapon( uintptr_t Address ) : m_address( Address ) {};

		// Validate and Return

		bool is_valid( ) { return m_address != 0; }
		uintptr_t get_address( ) { return m_address; }

		// Functions
	};
	CWeapon* Weaponmngr( );

	class CPlayerInfo {

	private:
		uintptr_t m_address;

	public:

		CPlayerInfo( ) : m_address( 0 ) {}
		explicit CPlayerInfo( uintptr_t address ) : m_address( address ) {}

		// Validate and Return

		bool is_valid( ) const { return m_address != 0; }
		uintptr_t get_address( ) const { return m_address; }

		// Functions

		int get_netID( ) const;
		float set_speed( float ) const;
	};
	CPlayerInfo* Playerinfo( );


	// Localplayer
	CPed* Localplayer( );

};