// CArenaWaveDef::operator=(const CArenaWaveDef&) -- memberwise assignment: base CDefClassBase::operator=, NumWaveCreatures, the Creatures vector by its operator=, ShortWave; returns *this
// Leaf: ??4CArenaWaveDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F25F60, length 45 bytes.
// Callees: CDefClassBase::operator= @ 0x00431F10 (manifest label "CThingBuildingDef::operator=" is
//          propagated across byte-identical bodies), vector<CArenaCreatureDef>::operator= @ 0x00F25F90.
// Identity: reached through the `jmp` thunk 0x00F25F50 in slot 19 of vtable 0x012FB2F0, the
// no-RTTI CArenaWaveDef vtable (see 0x00F25C60: its Transfer slot names NumWaveCreatures +0x28,
// Creatures +0x2c, ShortWave +0x38; sizeof 0x3c). The manifest name "CParentDefClassBase::operator="
// is propagated.
// Shape: compiler-generated memberwise assignment in declaration order: base out of line, the
// long through eax, the vector out of line, the bool through dl.

// Port (wfr3 C09, 2026-12-02): onto engine/CArenaWaveDef.h (operator= declared under FABLE_RETAIL_ARENA_WAVE_ASSIGNMENT_DECL_PASS29, the
//   landed 0x00F281E0 define) with the STLport operator= declared only (FABLE_RETAIL_STLP_VECTOR_ASSIGN: retail calls
//   std::vector<CArenaCreatureDef>::operator= 0x00F25F90 out of line).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ARENA_WAVE_ASSIGNMENT_DECL_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CArenaWaveDef.h"

CArenaWaveDef& CArenaWaveDef::operator=(const CArenaWaveDef& other)
{
    CDefClassBase::operator=(other);
    NumWaveCreatures = other.NumWaveCreatures;
    Creatures = other.Creatures;
    ShortWave = other.ShortWave;
    return *this;
}
