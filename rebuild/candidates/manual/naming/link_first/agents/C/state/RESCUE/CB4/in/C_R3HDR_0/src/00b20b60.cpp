// CSplineRandomOffsetData::Copy(const CSplineRandomOffsetData& other) -- copies the two flag bytes (+0x2d, then +0x2c) and assigns the two key vectors at +0x30 / +0x3c out of line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B20B60, length 49 bytes.
// Leaf: ?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z
// Callees: vector<...>::operator= @ 0x0075B8D0 (x2, `__fastcall`, source by address).
// The manifest label "CSimVoice::operator=" is propagated: the body returns nothing (`ret 4` with no `mov eax,esi`), its
// only caller (0x00B22467, in the CPSCSplineBase / CSplinePosParamData code) passes a pointer loaded from +0x24 of
// the source object, and the copied members (+0x2c..+0x47) are not CSimVoice's. Name: Ego_r.pdb and FableWin.pdb ?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z.
// Shape: the bytes copied in source order (+0x2d first) through al / cl, each vector's source formed with `lea`,
// the second by advancing the source register (`add edi,3Ch`).
// Naming (NF138, 2026-11-20; q4802): the local VC6-era CKeyVector stand-in replaced by the STLport vector<C3DVector> of the shared
//   stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_ASSIGN: operator= declared, called out of line) over engine/C3DVector.h; 0x0075B8D0
//   now binds Ego_r.pdb / FableWin.pdb ??4?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEAAV01@ABV01@@Z (its self leaf).
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"

#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS
#define FABLE_RETAIL_CPSCSPLINEBASE_NO_CONTAINERS_NESTED
#include "engine/CArray.h"
#include "engine/CPSCSplineBase.h"

void NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::Copy(const CSplineRandomOffsetData& other)
{
    ResetEachFrame = other.ResetEachFrame;
    OffsetOnlyAtStartup = other.OffsetOnlyAtStartup;
    SplinePosOffsetLimits = other.SplinePosOffsetLimits;
    SplinePosOffsetSpeed = other.SplinePosOffsetSpeed;
}
