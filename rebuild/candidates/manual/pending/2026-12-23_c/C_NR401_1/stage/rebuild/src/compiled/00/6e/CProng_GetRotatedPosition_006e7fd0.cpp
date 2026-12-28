// public: C3DVector __thiscall CDefendingCombatantInfo::CProng::GetProngVector(float) const
// Leaf: ?GetProngVector@CProng@CDefendingCombatantInfo@@QBE?AVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7FD0.
// Callee: C3DVector::Rotate 0x00A13C60.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "engine/C3DVector.h"
#include "engine/CDefendingCombatantInfo.h"

C3DVector CDefendingCombatantInfo::CProng::GetProngVector(float angle) const
{
    C3DVector v = Prong;
    v.Rotate(C3DVector(0.0f, 0.0f, 1.0f), angle);
    return v;
}
