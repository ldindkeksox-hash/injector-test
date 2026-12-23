#pragma once

class CVehicle {

private:
	uintptr_t m_address;

public:

	CVehicle( ) : m_address( 0 ) {}
	explicit CVehicle( uintptr_t address ) : m_address( address ) {}

};