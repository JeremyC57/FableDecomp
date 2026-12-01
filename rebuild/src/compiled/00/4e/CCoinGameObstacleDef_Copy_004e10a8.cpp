// CCoinGameObstacleDef::Copy(const CDefClassBase* other) -- copy another obstacle def into this one (base def fields, then Radius)
// Leaf: ?Copy@CCoinGameObstacleDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E10A8, 25 bytes, `ret 4`; vtable 0x0123D430 slot 2 (after the dtor pair).
// NF562 (2026-12-01, NF554 slot-named row): was the row-local __fastcall ?Copy@CCoinGameObstacleDef@@QAIXHPBVCDefClassBase@@@Z on a pad model;
//   now the override of engine/CCoinGameObstacleDef.h (FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26) in the form of the landed SubDef Copy rows
//   (0x004F9145, 0x00676A50): the implicit operator= (CDefClassBase::operator= 0x00431F10, then Radius +0x28). Self = the slot label
//   (FableWin.pdb). NF542-2: FableWin's Copy (0x01BB666D) makes one call, ??4CCoinGameObstacleDef@@QAEAAV0@ABV0@@Z, the implicit assignment that
//   retail expands to the base ??4 call plus the Radius copy.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOINGAMEOBSTACLEDEF_PASS26
#include "engine/CCoinGameObstacleDef.h"

void CCoinGameObstacleDef::Copy(const CDefClassBase* other)
{
    *this = *(const CCoinGameObstacleDef*)other;
}
