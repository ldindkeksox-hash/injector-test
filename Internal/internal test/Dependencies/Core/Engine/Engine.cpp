#include "Engine.h"

rage::fvector2 Engine::ViewMatrix( rage::vector3 pos ) {

    D3DXMATRIX viewMatrix = *reinterpret_cast<D3DXMATRIX*>(
        *reinterpret_cast<uintptr_t*>(Core::pViewport) + 0x24C
    );
    D3DXMatrixTranspose( &viewMatrix, &viewMatrix );

    D3DXVECTOR4 right   = { viewMatrix._21, viewMatrix._22, viewMatrix._23, viewMatrix._24 };
    D3DXVECTOR4 up      = { viewMatrix._31, viewMatrix._32, viewMatrix._33, viewMatrix._34 };
    D3DXVECTOR4 forward = { viewMatrix._41, viewMatrix._42, viewMatrix._43, viewMatrix._44 };

    D3DXVECTOR3 screenPos = {

        (right.x * pos.x) + (right.y * pos.y) + (right.z * pos.z) + right.w,
        (up.x * pos.x) + (up.y * pos.y) + (up.z * pos.z) + up.w,
        (forward.x * pos.x) + (forward.y * pos.y) + (forward.z * pos.z) + forward.w

    };

    if (screenPos.z <= 0.1f)
        return rage::fvector2( 0, 0 );

    screenPos.z = 1.0f / screenPos.z;

    screenPos.x *= screenPos.z;
    screenPos.y *= screenPos.z;

    float screenWidth  = ImGui::GetIO( ).DisplaySize.x;
    float screenHeight = ImGui::GetIO( ).DisplaySize.y;

    float center_x = screenWidth  / 2.0f;
    float center_y = screenHeight / 2.0f;


    screenPos.x = center_x + (0.5f * screenPos.x * screenWidth + 0.5f);
    screenPos.y = center_y - (0.5f * screenPos.y * screenHeight + 0.5f);

    return rage::fvector2( screenPos.x, screenPos.y );
}

rage::vector3 Engine::BonePosition( uintptr_t entity, int boneIndex ) {

    uintptr_t FragInstance = *reinterpret_cast<uintptr_t*>(entity + Core::pFraginst);
    if (!FragInstance) return {};

    uintptr_t Pointer = *reinterpret_cast<uintptr_t*>(FragInstance + 0x68);
    if (!Pointer) return {};

    uintptr_t Skeleton = *reinterpret_cast<uintptr_t*>(Pointer + 0x178);
    if (!Skeleton) return {};

    uintptr_t SkeletonData = *reinterpret_cast<uintptr_t*>(Skeleton);
    uint16_t BoneCount = *reinterpret_cast<uint16_t*>(SkeletonData + 24);
    if (BoneCount == 0) return {};

    uintptr_t MappingTable = *reinterpret_cast<uintptr_t*>(SkeletonData + 16);
    if (!MappingTable) return {};

    uintptr_t CurrentEntry = *reinterpret_cast<uintptr_t*>(MappingTable + (boneIndex % BoneCount) * sizeof( uintptr_t ));
    int Index = -1;

    while (CurrentEntry) {

        if (boneIndex == *reinterpret_cast<int*>(CurrentEntry)) {
            Index = *reinterpret_cast<int*>(CurrentEntry + 4);
            break;
        }

        CurrentEntry = *reinterpret_cast<uintptr_t*>(CurrentEntry + 8);
    }
    if (Index == -1) return {};

    uintptr_t BasePtr = *reinterpret_cast<uintptr_t*>(Skeleton + 0x8);
    if (!BasePtr) return {};

    uintptr_t BoneMatrix = *reinterpret_cast<uintptr_t*>(Skeleton + 0x18);
    if (!BoneMatrix) return {};

    uintptr_t Offset = BoneMatrix + (static_cast<uintptr_t>(Index) << 6);

    D3DXMATRIX Matrix = *reinterpret_cast<D3DXMATRIX*>(BasePtr);

    D3DXVECTOR3 BonePos = *reinterpret_cast<D3DXVECTOR3*>(Offset + 0x30);

    D3DXVECTOR4 wPos;
    D3DXVec3Transform( &wPos, &BonePos, &Matrix );

    return rage::vector3( wPos.x, wPos.y, wPos.z );
}
rage::fvector2 Engine::BoneViewMatrix( uintptr_t entity, int boneIndex ) { return ViewMatrix( BonePosition( entity, boneIndex ) ); }

bool Engine::SetGameMouseFocus( bool focus ) {

    uintptr_t g_CursorFlag = 0;
    if (!g_CursorFlag) {

        uintptr_t g_CursorFlagptr = _Meow.Scan( "conhost-v2.dll", "80 3D ? ? ? ? ? 75 ? B0 ?", 0 );

        int32_t rel = *reinterpret_cast<int32_t*>(g_CursorFlagptr + 2);
        uintptr_t resolved = g_CursorFlagptr + 7 + rel;

        g_CursorFlag = resolved;
    }

    if (*reinterpret_cast<bool*>(g_CursorFlag) != focus) {
        *reinterpret_cast<bool*>(g_CursorFlag) = focus;
    }

    return *reinterpret_cast<bool*>(g_CursorFlag);
}

bool Engine::on_screen( rage::fvector2 pos ) {
    return pos.x >= 0.1f && pos.y >= 0.1f && pos.x <= ImGui::GetIO( ).DisplaySize.x && pos.y <= ImGui::GetIO( ).DisplaySize.y;
}