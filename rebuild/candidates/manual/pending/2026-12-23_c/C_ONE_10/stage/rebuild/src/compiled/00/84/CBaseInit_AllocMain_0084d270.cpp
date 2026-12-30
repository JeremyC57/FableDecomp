// NCameraModes::CBaseInit::AllocMain(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) const -- allocate the mode, seed three fields from the def
// Leaf: ?AllocMain@CBaseInit@NCameraModes@@QBEPAVCBase@2@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084D270, oracle length 47 bytes.
// Callees: virtual slot 0 of `this` (the allocator).
//
// Retail bytes:  mov edx,[esp+4] ; mov eax,[ecx] ; push esi ; mov esi,[esp+0Ch] ; push esi ; push edx ; call [eax] ;
//                mov ecx,[esi] ; mov edx,[ecx+4Ch] ; mov [eax+0Ch],edx ; mov ecx,[esi] ; fld dword ptr [ecx+50h] ;
//                fmul dword ptr [__real@1/360] ; fstp dword ptr [eax+4] ; mov edx,[esi] ; mov ecx,[edx+54h] ; mov [eax+8],ecx ; pop esi ; ret 8
// The def pointer is a reference whose pointee is re-read before each field (the stores into the
// new mode may alias it); the float is scaled by the literal 1/360 (`fld member ; fmul literal`).
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_BASEINIT_FRIEND_ONE
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CBaseInit.h"

namespace NCameraModes {
CBase* CBaseInit::AllocMain(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const
{
    CBase* mode = Alloc(manager, def);
    mode->DefaultObservedPositionZOffset = def->LookOffsetZ;
    mode->DefaultFOV = def->FOV / 360.0f;
    mode->DefaultRollAngle = def->RollAngle;
    return mode;
}
}
