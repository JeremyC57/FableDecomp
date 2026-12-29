// CHitLocationsDef::Copy(const CDefClassBase*) -- copy a def of the same class: the CDefClassBase part (operator= 0x00431F10), then
//   the HitLocations vector (vector<long>::operator= 0x00454886)
// Leaf: ?Copy@CHitLocationsDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00454993, thiscall, one stack argument.
// Identity: ??_7CHitLocationsDef@@6B@ (retail 0x01232CB4) slot 19, the CDefClassBase::Copy override (landed witness 0x0045264E);
//   Ego_r.pdb + FableWin.pdb ?Copy@CHitLocationsDef@@UAEXPBVCDefClassBase@@@Z. The member at +0x28 is Ego_r.pdb
//   CHitLocationsDef::HitLocations, a STLport 4.6.2 std::vector<long>; FABLE_RETAIL_STLP_VECTOR_ASSIGN keeps vector<long>::operator=
//   (0x00454886) out of line.
// Respell (wfn4 F-WN3A-3): was the free stand-in ?CHitLocationsDef_Copy@@YIXPAVCHitLocationsDef@@HPBV1@@Z on a row-local
//   CHitLocationsDef (a 0x28-byte base pad); now the override declared by engine/CHitLocationsDef.h, the parameter the PDB's
//   const CDefClassBase* (the source def is the same class, as the def copy protocol guarantees).
// Size mode: 0x00454993 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CHitLocationsDef.h"
void CHitLocationsDef::Copy(const CDefClassBase* src)
{
    const CHitLocationsDef* other = static_cast<const CHitLocationsDef*>(src);
    CDefClassBase::operator=(*other);
    HitLocations = other->HitLocations;
}
