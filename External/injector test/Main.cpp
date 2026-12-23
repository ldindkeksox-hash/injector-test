#include "Includes.h"

auto& _Inj = Injector::Get( );

int main( ) {

	// Setup

	SetConsoleTitleA( "INJEACTOROOROROOROR" );

	std::cout << "\n" << INFO << "Waiting for FiveM to launch...\n\n";

	while (_Inj.process_name == nullptr) {

		_Inj.Find( );

		if (_Inj.process_name != 0)
			break;

		Sleep( 10 );
	}

	std::cout << SUCCESS << _Inj.process_name << " found !\n\n";

	if (_Inj.process_name) {
		_Inj.Process( _Inj.process_name );
		_Inj.Library( );
	}

	// Injection

	_Inj.Inject( );

	std::cout << INFO << "Programm automatically closes in 5 seconds..";

	Sleep( 5000 );

	exit( 0 );

	return 1;
}