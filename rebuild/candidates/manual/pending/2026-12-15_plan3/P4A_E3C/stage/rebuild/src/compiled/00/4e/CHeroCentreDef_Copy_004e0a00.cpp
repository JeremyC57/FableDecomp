// CHeroCentreDef::Copy(const CDefClassBase* other) -- copy another CHeroCentreDef; the class adds no members to CSubDefClassBase (Ego_r
//   sizeof 0x25), so the whole copy is CDefClassBase::operator= and the call is a tail jump.
// Shape: the base assignment is called directly (as the landed CGuildMasterDef::Copy 0x00454248): `*this = *static_cast<...>(other)` gives the
//   same 5 bytes but also emits the implicit ??4CHeroCentreDef / ??4CSubDefClassBase COMDATs, which have no retail home.
// Leaf: ?Copy@CHeroCentreDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A00, 5 bytes: `jmp` to ??4CDefClassBase@@QAEAAV0@ABV0@@Z 0x00431F10 (thiscall, same argument).
// Identity (P4A_E3C): slot 19 of CHeroCentreDef's vftable 0x0123BE54 (RTTI .?AVCHeroCentreDef@@ : CSubDefClassBase); the Ego_r.pdb and
//   FableWin.pdb name sets; declared by engine/CHeroCentreDef.h FABLE_RETAIL_CHEROCENTREDEF_VIRTUAL_MODEL. Was the free stand-in
//   _CHeroCentreDef_Copy forwarding to _ForwardTarget_00431f10.
#define FABLE_RETAIL_CHEROCENTREDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CHeroCentreDef.h"
void CHeroCentreDef::Copy(const CDefClassBase* other)
{
    CDefClassBase::operator=(*other);
}
