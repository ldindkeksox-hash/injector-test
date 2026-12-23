#pragma once

#include <Windows.h>
#include <process.h>
#include <iostream>
#include <string>
#include <thread>
#include <math.h>
#include <WinUser.h>

// d3d11
#include <d3d11.h>
#include <tchar.h>
#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")

// d3d9
#include <d3d9.h>
#include <d3dx9.h>
#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")
#pragma comment(lib, "dwmapi.lib")

// Framework

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

// Utils 

#include "Singleton.h"

#include "Xor.h"

#include "Meowmery.h"
#include "Direct_Syscalls.h"

#include "Spoof_Call.h"

// Core

#include "Core.h"
#include "Engine.h"

// Front/Back end

#include "Frontend.h"
#include "Backend.h"

// Features

#include "Functions.h"

#include "Invoker.h"
#include "Visuals.h"


extern LRESULT ImGui_ImplWin32_WndProcHandler( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam );
typedef HRESULT( __stdcall* OriginalFnPresent )(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);

