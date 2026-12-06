// CThingNoise::Alloc() -- class-factory hook: CThing's pooled operator new(sizeof(CThingNoise) = 0x98, false), then the out-of-line default constructor
// Leaf: ?Alloc@CThingNoise@@SIPAVCClass@@XZ
// Retail: Fable.exe @ 0x00527380, 26 bytes (`xor dl,dl ; mov ecx,0x98 ; call CThing::operator new 0x004C7380 ; test eax,eax ; je ; mov ecx,eax ;
//   jmp CThingNoise::CThingNoise 0x00838530 ; xor eax,eax ; ret`): `new (false) CThingNoise` (the landed CThingObject::Alloc 0x00527320 form), the ctor call a
//   sibling tail jump. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingNoise@@SIPAVCClass@@XZ; ctor Ego_r.pdb + FableWin.pdb ??0CThingNoise@@QAE@XZ (user-declared, public, in both PDBs' type records:
//   R1_CTOR_FLAGS.tsv), so the header declares it (R1). Model: the shared header, no local class.
//   The header's default branch (no FABLE_RETAIL_HEARING) declares Alloc; FABLE_RETAIL_CTHINGNOISE_CTOR (add-only, this row) declares the ctor.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHINGNOISE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThingNoise.h"

CClass* __fastcall CThingNoise::Alloc()
{
    return new (false) CThingNoise;
}