// CThingVillage::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof(CThingVillage) = 0xE0, false), then the out-of-line default constructor
// Leaf: ?Alloc@CThingVillage@@SIPAVCClass@@XZ
// Retail: Fable.exe @ 0x0052AC70, 26 bytes (`xor dl,dl ; mov ecx,0xe0 ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp CThingVillage::CThingVillage 0x005299C0 ; xor eax,eax ; ret`): `new (false) CThingVillage` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingVillage@@SIPAVCClass@@XZ; ctor FableWin.pdb ??0CThingVillage@@QAE@XZ (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
//   Preamble: the landed includer CThingManager_InitThingTypes_00522A20.cpp's macros (the row that registers every Alloc), plus
//     FABLE_RETAIL_CTHING_OPERATORNEW (CThing::operator new) and the class's ctor declaration.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGVILLAGE_CTOR
#include "rebuild_abi.h"
#include "engine/CThingVillage.h"

CClass* __fastcall CThingVillage::Alloc()
{
    return new (false) CThingVillage;
}