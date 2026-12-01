// CThingCreatureBase::GetCurrentMeshHeight() const -- distance from the creature's position to its appearance's "EYE_SET_L" dummy (1.0 when the dummy is missing)
// Leaf: ?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661AA0, length 145 bytes (padded to 160), `ret`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, NGraphicAppearance::CTCGraphicAppearance::GetDummyObject @ 0x004C08C0,
//   CCharString::~CCharString @ 0x0099EAE0, CThing::GetPos @ 0x004C73D0. Data: "EYE_SET_L" @ 0x0125AAD0, 1.0f @ 0x0122DED8.
// NF561 (2026-11-30, F559-7): identity: Ego_r.pdb 0x0053C850 ?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ is the same body (CCharString ctor,
//   GetDummyObject, ~CCharString, GetPos, then the square root: `_CIsqrt` in Ego_r, `fsqrt` here), and the Ego_r twin 0x00845420 of the caller
//   0x0084D8B0 tail-jumps to it where retail calls 0x00661AA0 (evidence/identity/callseq_f559.txt; the coordinator reproduced the tie);
//   FableWin 0x01D99DA0 is the same function (GetTCGraphicAppearance, GetDummyObject, GetPos, GetAccurateMagnitude). Both PDBs spell it
//   ?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ, which the table already binds here from 0x0084D8B0 (NF559 B3). Onto engine/CThingCreatureBase.h
//   (the declaration sits under FABLE_RETAIL_CTHINGCREATUREBASE_MESHSIZE + FABLE_RETAIL_CTHINGCREATUREBASE_GETCURRENTMESHHEIGHT, HP33's
//   dedicated opt-in for F559-11; the PASS26 borrow is gone). Was the row-local ?ComputeDistanceToMorphDummy@CThing@@QAEMXZ (a name in no PDB set; the catalog label followed it).
// Shape: the dummy name is a named local in its own `{}` block; the lookup result is kept negated in bl across its destructor
//   (`neg ; sbb ; inc` = `? false : true`); the appearance pointer is read after the string ctor (ecx before the argument pushes).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_MESHSIZE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCURRENTMESHHEIGHT   // HP33: the dedicated opt-in (was the borrowed FABLE_RETAIL_PHYSICAL_SHIELD_EFFECT_PASS26)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#include <math.h>
#pragma intrinsic(sqrt)
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CThingCreatureBase.h"

float CThingCreatureBase::GetCurrentMeshHeight() const
{
    C3DVector dummyPos;
    CRightHandedSet dummySet;
    bool missing;
    {
        CCharString name("EYE_SET_L");
        const NGraphicAppearance::CTCGraphicAppearance* appearance = GetTCGraphicAppearance();
        missing = appearance->GetDummyObject(name, 0, 0, dummyPos, dummySet, 1.0f) ? false : true;
    }
    if (missing)
        return 1.0f;
    const C3DVector& pos = GetPos();
    float dx = dummyPos.X - pos.X;
    float dy = dummyPos.Y - pos.Y;
    float dz = dummyPos.Z - pos.Z;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}
