#include "Injector.h"

char* Injector::Find( ) {

	HANDLE snapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0 );
	if (snapshot == INVALID_HANDLE_VALUE) {
		return nullptr;
	}

	PROCESSENTRY32 processEntry{};
	processEntry.dwSize = sizeof( PROCESSENTRY32 );

	std::regex processPattern( "^FiveM(?:_b\\d+)?_(?:GTA|Game)Process\\.exe$", std::regex_constants::icase );

	if (Process32First( snapshot, &processEntry )) {
		do {
			std::string processName = processEntry.szExeFile;

			if (std::regex_match( processName, processPattern )) {
				CloseHandle( snapshot );

				char* result = new char[processName.size( ) + 1];
				strcpy_s( result, processName.size( ) + 1, processName.c_str( ) );

				process_name = result;

				return result;
			}
		} while (Process32Next( snapshot, &processEntry ));
	}

	CloseHandle( snapshot );
	return nullptr;
}

void Injector::Process( const char* process_name ) noexcept {

	HANDLE process_snapshot = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, NULL );
	if (process_snapshot == INVALID_HANDLE_VALUE)
		return;

	PROCESSENTRY32 process_entry;
	process_entry.dwSize = sizeof( PROCESSENTRY32 );

	while (Process32Next( process_snapshot, &process_entry ))
		if (!strcmp( process_entry.szExeFile, process_name ))
			this->process_index = process_entry.th32ProcessID;

	this->process_flags = PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION |
		PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION;
	CloseHandle( process_snapshot );
}

void Injector::Library( ) noexcept {

	char cDir[MAX_PATH];
	if (GetCurrentDirectoryA( MAX_PATH, cDir ) == 0)
		return;

	auto library_name = std::string( cDir ) + "\\Internal.dll";
	if (library_name.empty( ))
		return;

	GetFullPathNameA( library_name.c_str( ), MAX_PATH, this->library_path, 0 );
}

bool Injector::Adhesive( HANDLE process_handle ) {

	HMODULE hModules[1024];
	DWORD cbNeeded;

	if (!EnumProcessModules( process_handle, hModules, sizeof( hModules ), &cbNeeded ))
		std::cout << ERROR << "Failed to iterate Modules.\n";

	for (unsigned int i = 0; i < (cbNeeded / sizeof( HMODULE )); i++) {

		TCHAR szModName[MAX_PATH];

		if (GetModuleFileNameEx( process_handle, hModules[i], szModName, sizeof( szModName ) / sizeof( TCHAR ) ))
			if (_stricmp( szModName, "adhesive.dll" ) == 0)
				return true;

	}

	return false;
}

void Injector::Inject( ) {

	if (!process_index)
		return;

	std::cout << INFO << "Initiating Injection process...\n\n";
	std::cout << INFO << "Attempting OpenProcess(...) and VirtualAlloc(...)\n";

	HANDLE process_handle = OpenProcess( PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, process_index );
	if (!process_handle)
		return;

	LPVOID memory_allocated = VirtualAllocEx( process_handle, NULL, sizeof( library_path ), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE );

	std::cout << SUCCESS << "Retreived handle and Allocated Memory ! \n\n";

	if (memory_allocated != nullptr) {

		std::cout << INFO << "Attempting WriteProcessMemory(...) and NtCreateThreadEx(...)\n";

		WriteProcessMemory( process_handle, memory_allocated, library_path, sizeof( library_path ), NULL );

		{
			FARPROC loadLibraryAddr = GetProcAddress( GetModuleHandleA( "kernel32.dll" ), "LoadLibraryA" );
			if (loadLibraryAddr == NULL) {

				std::cout << ERROR << " Failed to get address of LoadLibraryA!" << std::endl;

				VirtualFreeEx( process_handle, memory_allocated, 0, MEM_RELEASE );
				CloseHandle( process_handle );

				return;
			}

			NtCreateThreadEx_t NtCreateThreadEx = (NtCreateThreadEx_t)GetProcAddress( GetModuleHandleA( "ntdll.dll" ), "NtCreateThreadEx" );
			if (NtCreateThreadEx == NULL) {

				std::cout << ERROR << " Failed to get address of NtCreateThreadEx!" << std::endl;

				VirtualFreeEx( process_handle, memory_allocated, 0, MEM_RELEASE );
				CloseHandle( process_handle );

				return;
			}

			NtCreateThreadEx( &hThread, THREAD_ALL_ACCESS, 0, process_handle, loadLibraryAddr, memory_allocated, FALSE, 0, 0, 0, 0 );
		}

		std::cout << SUCCESS << "Sucessfully written memory and created thread ! \n\n";

		isLoaded = Adhesive( process_handle );
	}

	WaitForSingleObject( hThread, INFINITE );

	std::cout << INFO << "Releasing Allocated Memory.\n";
	VirtualFreeEx( process_handle, memory_allocated, 0, MEM_RELEASE );

	std::cout << INFO << "Closing Thread handle.\n";
	CloseHandle( hThread );

	std::cout << INFO << "Closing Process handle.\n\n";
	CloseHandle( process_handle );

	if (!isLoaded) {
		std::cout << SUCCESS << "Adhesive is not Loaded ! \n\n";
	}
	else {
		std::cout << ERROR << "Adhesive is Loaded, ggs ! \n\n";
	}

	std::cout << SUCCESS << "Injected ! \n\n";
}