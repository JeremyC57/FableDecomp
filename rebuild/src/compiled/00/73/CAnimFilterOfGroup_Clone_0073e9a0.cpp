// CAnimFilterOfGroup::Clone() const -- vftable slot 1: a heap copy of the filter through the out-of-line (const CCharString&) constructor.
// Leaf: ?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E9A0, length 34 bytes, thiscall; vftable 0x01267568 slot 1. Ego_r 0x00526A10 + FableWin
//   0x01DD34C0 ?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ.
// Callees: operator new 0x00BFEA1A (12 bytes), CAnimFilterOfGroup::CAnimFilterOfGroup(const CCharString&) 0x0073E8F0
//   (FableWin ??0CAnimFilterOfGroup@@QAE@ABVCCharString@@@Z; returns this, handed back directly).
// Port + respell (agent BEH43, run uAF; landing beh42 ruling 5): was ?Clone@CAnimFilterOfGroup@@UAEPAV1@XZ (non-const, covariant return,
//   row-local class with a made-up slot 0); now the PDB member on the shared header engine/CAnimFilterOfGroup.h (its `_CTOR` opt-in declares
//   the out-of-line constructor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_CTOR
#include "fable_string.h"
#include "engine/CAnimFilterOfGroup.h"

CAnimFilterBase* CAnimFilterOfGroup::Clone() const
{
    return new CAnimFilterOfGroup(Group);
}
