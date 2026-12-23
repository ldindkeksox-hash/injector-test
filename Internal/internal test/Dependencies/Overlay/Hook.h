#pragma once

#include "Includes.h"

// fontesie helped me +rep

namespace Steam {

	__int64 __fastcall CreateHook( __int64 funcaddr, __int64 detourfuncaddr, __int64* origfunc, int a4 ) {

		__int64 result;     // rax
		__int64 v5;         // rbx
		unsigned __int8 v6; // di
		__int64 v7;         // [rsp+50h] [rbp+18h] BYREF

		DWORD dwOldProtection;

		v7 = 0LL;
		if (origfunc)
			*origfunc = 0LL;


		auto mdl = reinterpret_cast<uintptr_t>(GetModuleHandleA( "GameOverlayRenderer64.dll" ));

		if (!mdl)
			return 0;

		using cHook = std::add_pointer_t<__int64( __int64, __int64, __int64*, __int64*, int )>;
		auto Func = reinterpret_cast<cHook>(Core::fHookFunc);

		if (!Func)
			return 0;

		uintptr_t trampoline = mdl + 0x8EFC7; // Just how u wanted it "Hunter": jmp QWORD PTR [rax]

		VirtualProtect( (void*)trampoline, sizeof( void* ), PAGE_EXECUTE_READWRITE, &dwOldProtection );

		*(unsigned char*)trampoline = 0xFF;
		*(unsigned char*)(trampoline + 1) = 0x23;

		VirtualProtect( (void*)trampoline, sizeof( void* ), dwOldProtection, &dwOldProtection );

		result = spoof_call<__int64, __int64, __int64, __int64*, __int64*, int>(
			reinterpret_cast<void*>(trampoline), Func, funcaddr, detourfuncaddr, origfunc, &v7, a4
		);

		v5 = v7;
		v6 = result;

		if (v7)
		{
			uintptr_t Steamvar = *(uintptr_t*)(Core::gSteamvar);

			*(uintptr_t*)Steamvar = v5;
			*(uintptr_t*)&Steamvar = Steamvar + 8;

			return v6;
		}

		return result;
	}

	void _Hook( __int64 present, __int64* orig ) {

		static uintptr_t present_addr = 0;

		present_addr = Core::gPresent;

		{
			CreateHook( present_addr, present, orig, true ); 
		}

	}


}