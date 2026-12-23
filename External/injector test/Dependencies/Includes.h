#pragma once

#include <Windows.h>
#include <iostream>
#include <stdio.h>
#include <tchar.h>
#include <Psapi.h>
#include <regex>
#include <TlHelp32.h>
#include <winternl.h>

#include "Colors.h"

#include "Direct_Syscalls.h"
#include "Injector.h"

typedef NTSTATUS( NTAPI* NtCreateThreadEx_t )
(
	OUT PHANDLE hThread,
	IN ACCESS_MASK DesiredAccess,
	IN PVOID ObjectAttributes,
	IN HANDLE ProcessHandle,
	IN PVOID lpStartAddress,
	IN PVOID lpParameter,
	IN ULONG Flags,
	IN SIZE_T StackZeroBits,
	IN SIZE_T SizeOfStackCommit,
	IN SIZE_T SizeOfStackReserve,
	OUT PVOID lpBytesBuffer );
