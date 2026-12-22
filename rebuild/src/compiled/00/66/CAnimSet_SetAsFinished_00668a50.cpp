// CAnimSet::SetAsFinished(long frames) -- marks the set finished once and sets the per-frame alpha
// change so the current alpha fades out over `frames` frames (at least one).
// Leaf: ?SetAsFinished@CAnimSet@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00668A50, length 42 bytes. No callees.
// Name: Ego_r.pdb and FableWin.pdb list the member with this spelling.
// Body and layout: engine/CAnimSet.h (CurrentAlpha +0x2c, ChangeAlphaBy +0x38, the bit-field byte +0x51). The limit
// writes the parameter slot in place, and the flag byte is read once, or'ed and stored.
#include "engine/CAnimSet.h"

// The retail copy is a pick-any COMDAT: an inline member, kept by an address-of in this file only.
namespace {
typedef void (CAnimSet::*SetAsFinishedPtr)(long);
SetAsFinishedPtr AddressOfSetAsFinished() { return &CAnimSet::SetAsFinished; }
}
