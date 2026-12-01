// CDecapitationDef::Copy(const CDefClassBase* other) -- copy the base def, then the two own members (BodyParticleEffect +0x28, Head +0x2C)
// Leaf: ?Copy@CDecapitationDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1225, 31 bytes, thiscall, `ret 4`; reached only through vftable slot 19.
// Callees: CDefClassBase::operator= @ 0x00431F10.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 19 of vftable 0x0123D5E4, RTTI .?AVCDecapitationDef@@): onto engine/CDecapitationDef.h
//   (FABLE_RETAIL_CDECAPITATIONDEF_VIRTUAL_MODEL, slot 19 declaration) as the landed slot 18 row 0x004DED4E; FableWin.pdb
//   ?Copy@CDecapitationDef@@UAEXPBVCDefClassBase@@@Z (one PDB). Second check (NF542-2): FableWin's body calls ??4CDecapitationDef (the class's
//   assignment), which retail inlines: the ancestor ??4CDefClassBase call, then the two members; FableWin's vftable 0x0409E7EC has retail's slot
//   order (slots 18 Transfer / 20 GetSizeofClass agree_pdb by name). Was the row-local stand-in ?Copy@CDecapitationDef@@QAEXPBVCDefClassBase@@@Z.
#define FABLE_RETAIL_CDECAPITATIONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDecapitationDef.h"
#pragma optimize("s",on)

void CDecapitationDef::Copy(const CDefClassBase* other)
{
    CDefClassBase::operator=(*other);
    BodyParticleEffect = static_cast<const CDecapitationDef*>(other)->BodyParticleEffect;
    Head = static_cast<const CDecapitationDef*>(other)->Head;
}
