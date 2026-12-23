#pragma once

class CObject {

private:
	uintptr_t m_address;

public:

	CObject( ) : m_address( 0 ) {}
	explicit CObject( uintptr_t address ) : m_address( address ) {}

};