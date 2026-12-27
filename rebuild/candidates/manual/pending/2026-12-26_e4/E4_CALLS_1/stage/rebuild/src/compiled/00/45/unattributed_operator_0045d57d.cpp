// CCameraManagerSetDef::operator=(const CCameraManagerSetDef&) -- the base assignment, then the four members in declaration order
// Leaf: ??4CCameraManagerSetDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe @ 0x0045D57D, 45 bytes. Callee: CParentDefClassBase::operator= 0x00431ED0.
// Members: CameraManagerMain, CameraManagerCombat, CameraManagerPCMain, CameraManagerPCCombat (+0x3C..+0x48).
// Name: Ego_r.pdb / FableWin.pdb, whose type records flag it compiler-generated; so it is inline (pick-any) here and its body is written
//   out. The only caller is CCameraManagerSetDef::Copy (a tail jump). Was a stand-in named after the address.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMANAGERSETDEF_ASSIGN
#include "engine/CCameraManagerSetDef.h"

inline CCameraManagerSetDef& CCameraManagerSetDef::operator=(const CCameraManagerSetDef& other)
{
    CParentDefClassBase::operator=(other);
    CameraManagerMain = other.CameraManagerMain;
    CameraManagerCombat = other.CameraManagerCombat;
    CameraManagerPCMain = other.CameraManagerPCMain;
    CameraManagerPCCombat = other.CameraManagerPCCombat;
    return *this;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address, so that VC7.1 emits the inline function. Never called.
typedef CCameraManagerSetDef& (CCameraManagerSetDef::*TAssign)(const CCameraManagerSetDef&);
TAssign ReferenceAssign()
{
    return &CCameraManagerSetDef::operator=;
}
}
