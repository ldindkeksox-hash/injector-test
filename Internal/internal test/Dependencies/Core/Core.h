#pragma once

#include "Includes.h"
#include "Pools.h"

namespace Core {

	// Pattern

	inline uintptr_t
		gPresent,
		gSteamvar,
		fHookFunc;
	
	inline uintptr_t
		fViewMatrix,
		fPointer2Handle;

	inline uintptr_t
		pWorld,
		pReplayInterface,
		pViewport,
		pCamera;

	inline ObjectPool**  
		gPropPool;

	inline PedPool**
		gPedPool;

	inline VehiclePool*** 
		gVehiclePool;

	extern void Init( );
	extern void Pools( );
	extern void Present( );

	// Offsets

	inline uintptr_t
		pWeaponManager,
		pVehicleManager,
		pPlayerInfo;

	// WeaponManager

	inline uintptr_t
		pRange,
		pRecoil,
		pSpread,
		pCWeapon,
		pReloadMultiplier;

	// VehicleManager

	inline uintptr_t
		pGravity,
		pVelocity,
		pDoorStatus,
		pEngineHealth,
		pHandlingData;

	// PlayerInfo

	inline uintptr_t
		kArmor,
		kNetId;

	inline uintptr_t
		pPedTask,
		pFrameFlags,
		pConfigFlags;

	// CPed ???

	inline uintptr_t
		pFraginst;

	extern void Offsets( );
} 
