#include "Core.h"

namespace Core {

	void Init( ) {

        if (!_Meow.Retreive_Build( ))
            return;

        // Main Stuff
        {

            pWorld = _Meow.Scan( nullptr, "48 8B 05 ? ? ? ? 45 ? ? ? ? 48 8B 48 08 48 85 C9 74 07", 7 );
            pReplayInterface = _Meow.Scan( nullptr, "48 8D 0D ?? ?? ?? ?? 48 8B D7 E8 ?? ?? ?? ?? 48 8D 0D ?? ?? ?? ?? 8A D8 E8 ?? ?? ?? ?? 84 DB 75 13 48 8D 0D ?? ?? ?? ?? 48 8B D7 E8 ?? ?? ?? ?? 84 C0 74 BC 8B 8F", 7 );
            pViewport = _Meow.Scan( nullptr, "48 8B 15 ? ? ? ? 48 8D 2D ? ? ? ? 48 8B CD", 7 );
            pCamera = _Meow.Scan( nullptr, "48 8B 05 ? ? ? ? 48 8B 98 ? ? ? ? EB", 7 );

        }

        // Natives and shii --
        {

            fPointer2Handle = _Meow.Scan( nullptr, "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 20 8B 15 ? ? ? ? 48 8B F9 48 83 C1 10 33 DB", 0 );

        }
	}

    void Pools( ) {

        // Ped Pool
        {

            uintptr_t gPedPoolptr = 0;
            if (_Meow.versionIdx > 3258) {

                gPedPoolptr = _Meow.Scan( nullptr, "4C 8B 35 ? ? ? ? B8 ? ? ? ? 0F 57 F6 89 05 ? ? ? ? 49 63 76 10 4C 8B FE 85 F6 0F 84 ? ? ? ? 49 8B 46 08 49 FF CF FF CE 42 0F B6 0C 38", 0 );

                int32_t rel = *reinterpret_cast<int32_t*>(gPedPoolptr + 3);
                uintptr_t resolved = gPedPoolptr + 4 + rel;

                gPedPool = reinterpret_cast<PedPool**>(resolved);

            }
            else {

                gPedPool = reinterpret_cast<PedPool**>(_Meow.Scan( nullptr, "4C 8B 05 ?? ?? ?? ?? 0F 29 78 D8", 7 ));

            }
        }

        // Vehicle Pool
        {

            uintptr_t gVehiclePoolptr = _Meow.Scan( nullptr, "4C 8B 25 ? ? ? ? 8B 29 33 F6 49 8B 04 24 33 DB 4C 8D 71 08 44 8B 78 08 45 85 FF 0F 8E ? ? ? ? 4D 8B 0C 24 41 3B 59 08 7D 29 49 8B 51 30 44 8B C3 8B CB 49 C1 E8 05 83 E1 1F 44 8B D3 42 8B 04 82", 0 );

            int32_t rel = *reinterpret_cast<int32_t*>(gVehiclePoolptr + 3);
            uintptr_t resolved = gVehiclePoolptr + 4 + rel;

            gVehiclePool = reinterpret_cast<VehiclePool***>(resolved);
        }

        // Prop Pool
        {

            uintptr_t gPropPoolptr = _Meow.Scan( nullptr, "48 8B 05 ? ? ? ? 0F B7 50 10 48 8B 05", 0 );

            int32_t rel = *reinterpret_cast<int32_t*>(gPropPoolptr + 3);
            uintptr_t resolved = gPropPoolptr + 4 + rel;

            gPropPool = reinterpret_cast<ObjectPool**>(resolved);
        }

    }

    void Present( ) {

        gPresent  =  _Meow.Scan( "GameOverlayRenderer64.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 41 56 41 57 48 83 EC ? 41 8B E8", 0 ); // Present
		gSteamvar =  _Meow.Scan( "GameOverlayRenderer64.dll", "48 83 05 ? ? ? ? ? EB ? 4C 8D 44 24", 7 );                                          // Steamvar
        fHookFunc =  _Meow.Scan( "GameOverlayRenderer64.dll", "4C 89 4C 24 20 4C 89 44 24 18 48 89 54 24 10 48 89 4C 24 08 55", 0 );               // HookFunc
    }

    void Offsets( ) {

        pWeaponManager  = (_Meow.versionIdx < 2060) ? 0x10C8 :
                          (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 2699) ? 0x10D8 :
                          (_Meow.versionIdx >= 2802) ? 0x10B8 : 0;

        pVehicleManager = (_Meow.versionIdx >= 1604 && _Meow.versionIdx <= 2060) ? 0x0D28 :
                          (_Meow.versionIdx >= 2189 && _Meow.versionIdx <= 2699) ? 0x0D30 :
                          (_Meow.versionIdx >= 2802) ? 0x0D10 : 0;

        pPlayerInfo     = (_Meow.versionIdx >= 1604 && _Meow.versionIdx <= 2060) ? 0x10B8 :
                          (_Meow.versionIdx >= 2189 && _Meow.versionIdx <= 2699) ? 0x10C8 :
                          (_Meow.versionIdx >= 2802) ? 0x10A8 : 0;

        // Weapon Manager

        pRange            = (_Meow.versionIdx == 1604) ? 0x25C : 0x28C;
        pRecoil           = (_Meow.versionIdx == 1604) ? 0x2E8 : 0x2F4;
        pSpread           = (_Meow.versionIdx == 1604) ? 0x74  : 0x84 ;
        pCWeapon          = (_Meow.versionIdx >= 2802) ? 0x320 : 0x340;
        pReloadMultiplier = (_Meow.versionIdx == 1604) ? 0x12C : 0x134;

        // Vehicle Manager

        pGravity      = (_Meow.versionIdx >= 3258 && _Meow.versionIdx <= 3407) ? 0xC8C :
                        (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 3095) ? 0xC5C :
                        (_Meow.versionIdx == 1604) ? 0xC8C : 0;

        pVelocity     = (_Meow.versionIdx >= 2802 && _Meow.versionIdx <= 3407) ? 0x300 :
                        (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 2699) ? 0x320 :
                        (_Meow.versionIdx == 1604) ? 0x300 : 0;

        pDoorStatus   = (_Meow.versionIdx >= 3095 && _Meow.versionIdx <= 3407) ? 0x13C0 :
                        (_Meow.versionIdx >= 2802 && _Meow.versionIdx <= 2944) ? 0x1370 :
                        (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 2699) ? 0x1390 :
                        (_Meow.versionIdx == 1604) ? 0x1350 : 0;

        pEngineHealth = (_Meow.versionIdx >= 2802) ? 0x08E8 : 0x908;

        pHandlingData = (_Meow.versionIdx >= 3095 && _Meow.versionIdx <= 3407) ? 0x960 :
                        (_Meow.versionIdx >= 2802 && _Meow.versionIdx <= 2944) ? 0x918 :
                        (_Meow.versionIdx >= 2189 && _Meow.versionIdx <= 2699) ? 0x938 :
                        (_Meow.versionIdx == 2060) ? 0x908 :
                        (_Meow.versionIdx == 1604) ? 0x918 : 0;

        // Player Info

        kNetId = (_Meow.versionIdx <= 2802) ? 0x88 : 0xE8;

        // CPed ???

        kArmor       = (_Meow.versionIdx >= 2802 && _Meow.versionIdx <= 3407) ? 0x150C :
                       (_Meow.versionIdx >= 2545 && _Meow.versionIdx <= 2699) ? 0x1530 :
                       (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 2372) ? 0x14E0 :
                       (_Meow.versionIdx == 1604) ? 0x14B8 : 0;

        pPedTask     = (_Meow.versionIdx <= 2699) ? 0x146B : 0x144B;

        pFrameFlags  = (_Meow.versionIdx == 1604) ? 0x01F8 :
                       (_Meow.versionIdx >= 2060 && _Meow.versionIdx <= 2699) ? 0x0218 :
                       (_Meow.versionIdx >= 2802) ? 0x270 : 0;

        pConfigFlags = (_Meow.versionIdx >= 2802) ? 0x1444 :
                       (_Meow.versionIdx >= 2545 && _Meow.versionIdx <= 2699) ? 0x1464 :
                       (_Meow.versionIdx >= 1604 && _Meow.versionIdx <= 2372) ? 0x1414 : 0;

        pFraginst = (_Meow.versionIdx >= 2802) ? 0x1430 :
                    (_Meow.versionIdx >= 2545 && _Meow.versionIdx <= 2699) ? 0x1450 :
                    (_Meow.versionIdx >= 1604 && _Meow.versionIdx <= 2372) ? 0x1400 : 0;

    }
}