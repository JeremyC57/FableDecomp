// CThingAICreature::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof(CThingAICreature) = 0x1D8, false), then the out-of-line default constructor
// Leaf: ?Alloc@CThingAICreature@@SIPAVCClass@@XZ
// Retail: Fable.exe @ 0x005272E0, 26 bytes (`xor dl,dl ; mov ecx,0x1d8 ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp CThingAICreature::CThingAICreature 0x00831F80 ; xor eax,eax ; ret`): `new (false) CThingAICreature` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingAICreature@@SIPAVCClass@@XZ; ctor Ego_r.pdb + FableWin.pdb ??0CThingAICreature@@QAE@XZ (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
//   Preamble: the landed includer CThingManager_InitThingTypes_00522A20.cpp's macros (the row that registers every Alloc), plus
//     FABLE_RETAIL_CTHING_OPERATORNEW (CThing::operator new) and the class's ctor declaration.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_CTOR
#define FABLE_RETAIL_CWORLD
#include "rebuild_abi.h"
#include "engine/CThingAICreature.h"

CClass* __fastcall CThingAICreature::Alloc()
{
    return new (false) CThingAICreature;
}