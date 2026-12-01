// CHitLocationsDef::CHitLocationsDef() -- the compiler-generated default constructor of the header class: the out-of-line
//   CSubDefClassBase() 0x0044C0C0, this class's vftable 0x01232CB4, then HitLocations (the STLport vector<long> at +0x28) default-
//   constructed (three words zeroed from one cleared register)
// Leaf: ??0CHitLocationsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045264E, 29 bytes, thiscall. Identity: stores vtable 0x01232CB4, RTTI
//   .?AVCHitLocationsDef@@ : CSubDefClassBase; Ego_r.pdb / FableWin.pdb ??0CHitLocationsDef@@QAE@XZ.
// Port (wfn3 F-B1-4, unit with the scalar deleting destructor 0x00453BA8): was a row-local class (a made-up SZeroed member, a v00
//   slot); now the implicit constructor VC7.1 emits for the shared header class (engine/CHitLocationsDef.h, no header edit). This TU
//   also emits the class's vftable and ??_GCHitLocationsDef@@UAEPAXI@Z, which is the row 0x00453BA8 (an include of this file, the
//   Option S thin-row pattern of 0x0044F65A).
// Callees: CSubDefClassBase::CSubDefClassBase 0x0044C0C0, ??_7CHitLocationsDef@@6B@ 0x01232CB4.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CHitLocationsDef.h"
#pragma optimize("s",on)
// (size-optimised def TU: the deleting destructor pops the delete argument with `pop ecx`. The pragma follows the includes, F519-3:
//  the header inline copies this TU emits keep the default optimisation)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x00453BA8). Internal to this TU (anonymous namespace); never called.
void EmitCHitLocationsDef()
{
    delete new CHitLocationsDef;
}
}
