// CArenaWaveDef::CArenaWaveDef(const CArenaWaveDef&) -- copy constructor: base CSubDefClassBase(other) (the CDefClassBase copy out of line), own vtable, NumWaveCreatures, the Creatures vector by its copy constructor, ShortWave
// Leaf: ??0CArenaWaveDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F25C60, length 51 bytes.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C,
//          vector<CArenaCreatureDef> copy constructor @ 0x00F25D20.
// Identity: the manifest label "CParentDefClassBase::CParentDefClassBase" is propagated. Vtable
// 0x012FB2F0 has no complete-object locator (the TLC-added no-RTTI module), but its slot 18
// (0x00F261F0, the def Transfer) serialises "NumWaveCreatures" at +0x28, "Creatures" at +0x2c and
// "ShortWave" at +0x38, slot 20 (0x00F25CA0) returns sizeof = 0x3c, and slots 10..16 are the plain
// CDefClassBase ones (not a parent def). PDB CArenaWaveDef: NumWaveCreatures +0x28, Creatures
// (16-byte PDB vector) +0x2c, ShortWave +0x3c -- with the 12-byte retail vector ShortWave lands at
// +0x38, as the bytes show. The base is CDefClassBase directly (the scalar deleting destructor
// 0x00F25CB0 stores the CDefClassBase vtable 0x01230BA0 before the base destructor 0x009FC550).
// Shape: user-style memberwise copy constructor: base call, vtable store (scheduled after the
// first `lea`), the long through eax, the vector out of line, the bool through dl.
// Port (wfr3 C09, 2026-12-02): onto engine/CArenaWaveDef.h (copy constructor declared, sizeof 0x3c, the CSubDefClassBase base whose
//   implicit copy calls CDefClassBase(const CDefClassBase&) 0x0046644C: the landed CArenaCreatureDef copy 0x00F25DD0 form) with the
//   STLport vector copy constructor declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY: retail calls
//   std::vector<CArenaCreatureDef>'s copy 0x00F25D20 out of line). The implicit destructors are the landed default ctor 0x00F280E0's.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENACREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "engine/CArenaWaveDef.h"

CArenaWaveDef::CArenaWaveDef(const CArenaWaveDef& other)
    : CSubDefClassBase(other)
    , NumWaveCreatures(other.NumWaveCreatures)
    , Creatures(other.Creatures)
    , ShortWave(other.ShortWave)
{
}
