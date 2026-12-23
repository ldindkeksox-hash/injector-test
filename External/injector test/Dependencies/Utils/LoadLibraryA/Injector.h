#pragma once

#include "Includes.h"

class Injector : public Singleton<Injector> {

public:

	char* Find( );
	char* process_name;

	void Process( const char* ) noexcept;
	int process_index, process_flags;

	void Library( ) noexcept;
	char library_path[MAX_PATH];

	bool Adhesive( HANDLE );
	bool isLoaded;

	void Inject( );
	HANDLE hThread;

private:
	Direct_Syscalls& _Syscall = Direct_Syscalls::Get( );

};