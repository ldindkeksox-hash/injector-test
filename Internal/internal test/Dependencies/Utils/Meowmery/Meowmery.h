#pragma once

#include "Singleton.h"
#include "Spoof_Call.h"

#include <Windows.h>
#include <iostream>
#include <cstdint>
#include <string>
#include <vector>

class Meowmery : public Singleton<Meowmery>
{
public:

	uintptr_t Scan( const char* mod, const char* pattern, int length, size_t index = 0 );

	int Retreive_Build( );
	int versionIdx = -1;

	void* hook_function( void* target, void* hook, uintptr_t codecave );
};

inline Meowmery& _Meow = Meowmery::Get( );