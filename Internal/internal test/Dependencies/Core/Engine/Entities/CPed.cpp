#include "CPed.h"

// Postion

rage::vector3 CPed::get_position( ) const { 
	return *(rage::vector3*)(m_address + 0x90); 
}

void CPed::set_position( rage::vector3& pos ) const {
	*(rage::vector3*)(m_address + 0x90) = pos; 
}

// Health

float CPed::get_health( ) const { 
	return *(float*)(m_address + 0x280) - 100; 
}

float CPed::set_health( float Health ) const {
	return *(float*)(m_address + 0x280) = Health;
}

float CPed::get_mhealth( ) const {
	return *(float*)(m_address + 0x2A0);
}

bool CPed::is_dead( ) const {
	return get_health( ) <= 0;
}

// Armor

float CPed::get_armor( ) const {
	return *(float*)(m_address + Core::kArmor);
}

float CPed::set_armor( float Armor ) const {
	return *(float*)(m_address + Core::kArmor) = Armor;
}

// Pointers

// Localplayer*
CPed *CPed::Localplayer( ) {

	static CPed local_instance;
	static uintptr_t m_localped;

	if (!m_localped) {

		if (!Core::pWorld)
			return nullptr;

		uintptr_t world_ptr = *reinterpret_cast<uintptr_t*>(Core::pWorld);
		if (!world_ptr)
			return nullptr;

		uintptr_t localplayer_ptr = *reinterpret_cast<uintptr_t*>(world_ptr + 0x8);
		if (!localplayer_ptr)
			return nullptr;

		m_localped = localplayer_ptr;
	}

	// Keeps the instance alive, to avoid crashes :(
	local_instance = CPed( m_localped );

	return &local_instance;
}


// CWeapon*
CPed::CWeapon* CPed::Weaponmngr( ) { 
	static CWeapon weapon_instance;

	uintptr_t m_weaponmanager;
	{

		if (!is_valid( ))
			return nullptr;

		m_weaponmanager = *reinterpret_cast<uintptr_t*>(m_address + Core::pWeaponManager);
		if (!m_weaponmanager)
			return nullptr;

	}

	// Keeps the instance alive, to avoid crashes :(
	weapon_instance = CWeapon( m_weaponmanager );

	return &weapon_instance;
}


// CPlayerInfo*
CPed::CPlayerInfo* CPed::Playerinfo( ) {
	static CPlayerInfo playerinfo_instance;

	uintptr_t m_playerinfo;
	{

		if (!is_valid( ))
			return nullptr;

		m_playerinfo = *reinterpret_cast<uintptr_t*>(m_address + Core::pPlayerInfo);
		if (!m_playerinfo)
			return nullptr;

	}

	// Keeps the instance alive, to avoid crashes :(
	playerinfo_instance = CPlayerInfo( m_playerinfo );

	return &playerinfo_instance;
}

int CPed::CPlayerInfo::get_netID( ) const {
	return *(int*)(m_address + Core::kNetId);
}

float CPed::CPlayerInfo::set_speed( float Speed ) const {
	return *(float*)(m_address + 0x0CF0) = Speed;
}