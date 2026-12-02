// Leaf: ?Has@C@@QAEDXZ
// Naming (wfr3 C06 u26): the callee 0x0085F010 is the static __fastcall ?IsKnockedDown@NCreatureMode@@YI_NABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/NCreatureMode.h FABLE_RETAIL_NCREATUREMODE_QUERIES), was the stand-in member M::Check_0085f010 (thiscall):
//   both pass the thing in ecx, so the bytes are unchanged.
#include "rebuild_abi.h"
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/NCreatureMode.h"
extern "C" CThing* FABLE_FASTCALL Enemy_954130_A(void* self);
struct C { char p[0x14]; char s14; char Has(); };
char C::Has(){ CThing* m=Enemy_954130_A((char*)this+0x14); bool r=NCreatureMode::IsKnockedDown(*m); return (char)(r!=false); }