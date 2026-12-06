// CThingSoundEmitter::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof(CThingSoundEmitter) = 0xB8, false), then the out-of-line default constructor
// Leaf: ?Alloc@CThingSoundEmitter@@SIPAVCClass@@XZ
// Retail: Fable.exe @ 0x00527340, 26 bytes (`xor dl,dl ; mov ecx,0xb8 ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp CThingSoundEmitter::CThingSoundEmitter 0x008367B0 ; xor eax,eax ; ret`): `new (false) CThingSoundEmitter` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingSoundEmitter@@SIPAVCClass@@XZ; ctor Ego_r.pdb + FableWin.pdb ??0CThingSoundEmitter@@QAE@XZ (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
//   Preamble: the landed includer CThingManager_InitThingTypes_00522A20.cpp's macros (the row that registers every Alloc), plus
//     FABLE_RETAIL_CTHING_OPERATORNEW (CThing::operator new) and the class's ctor declaration.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR
#include "rebuild_abi.h"
#include "engine/CThingSoundEmitter.h"

CClass* __fastcall CThingSoundEmitter::Alloc()
{
    return new (false) CThingSoundEmitter;
}