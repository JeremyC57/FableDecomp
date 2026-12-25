// CBossDef::CBossDef() -- the definition's default constructor: CSubDefClassBase, the vtable, then the empty member vectors
// Leaf: ??0CBossDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE8C2, 47 bytes, thiscall, plain `ret` (size-optimised module).
// Identity (proven): stores vtable 0x0124185C (RTTI .?AVCBossDef@@); the zeroed vectors at +0x28, +0x34, +0x40 are Ego_r.pdb
//   CBossDef's vector members PhaseHealthPercent, Shots, TwinBladeMissesBeforeLunge (12-byte retail vectors after the 0x25-byte CSubDefClassBase part).
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0.
// Shape (family M041, representative 0x00457973): `optimize("s", on)` -- the base constructor out of line, the vtable
//   store, then each STLport vector's inline default constructor (three zero stores).
// Header debt: the base is modelled by its retail size, the scalar members before the first vector as opaque bytes
//   (Ego_r.pdb: none).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBOSSDEF_CTOR_DECL
#include "engine/CBossDef.h"
#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`

CBossDef::CBossDef()
{
}
