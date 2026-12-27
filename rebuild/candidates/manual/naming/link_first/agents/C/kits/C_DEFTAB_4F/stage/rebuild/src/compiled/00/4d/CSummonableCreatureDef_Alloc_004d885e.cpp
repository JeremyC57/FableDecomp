// CSummonableCreatureDef::Alloc() -- the def factory: new CSummonableCreatureDef, with the default constructor 0x004D4C3E out of line
// Leaf: ?Alloc@CSummonableCreatureDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D885E, 22 bytes, static __fastcall, plain `ret`. Name: Ego_r.pdb 0x004F3B12, FableWin.pdb 0x01BAEA4A.
// Shape: `push 30h ; call operator new ; test eax,eax ; je`, then a tail jump to the constructor, which returns `this`.
// Class: engine/CSummonableCreatureDef.h; both PDBs mark the default constructor compiler-generated, so none is declared and VC7.1 writes it in this unit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSummonableCreatureDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CSummonableCreatureDef::Alloc()
{
    return new CSummonableCreatureDef;
}
