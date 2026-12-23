#pragma once

#include <Windows.h>


extern "C" void __wreax( std::uint32_t ecx );
extern "C" void __syscall( );

class Direct_Syscalls : public Singleton<Direct_Syscalls>
{

public:

	DWORD RetrieveSyscallOpcode( const char* mod, const char* name )
	{
		HMODULE hMod = GetModuleHandleA( mod );
		if (!hMod) {
			return 0;
		}

		UINT_PTR pFunction = (UINT_PTR)GetProcAddress( hMod, name );
		return ((unsigned char*)(pFunction + 4))[0];
	}

	template <typename T, typename... Ts>
	auto Execute( std::uint32_t Opcode, Ts&&... args ) {
		__wreax( Opcode );
		return reinterpret_cast<T( * )(Ts...)>(__syscall)(std::forward<Ts>( args )...);
	}

};

inline Direct_Syscalls& _Syscall = Direct_Syscalls::Get( );