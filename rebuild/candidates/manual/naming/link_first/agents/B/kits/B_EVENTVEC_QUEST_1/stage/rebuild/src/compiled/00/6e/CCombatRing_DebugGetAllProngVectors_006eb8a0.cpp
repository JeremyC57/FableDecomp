// CCombatRing::DebugGetAllProngVectors(vector<pair<C3DVector,bool> >& out, float scale) -- debug view of the ring: every prong direction rotated by the ring's angle about +Z, scaled, paired with its blocked flag and appended to `out`
// Leaf: ?DebugGetAllProngVectors@CCombatRing@CDefendingCombatantInfo@@QBEXAAV?$vector@U?$pair@VC3DVector@@_N@std@@V?$allocator@U?$pair@VC3DVector@@_N@std@@@2@@std@@M@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EB8A0, length 253 bytes (`ret 8`).
// Callees: C3DVector::Rotate(const C3DVector& axis, float angle) 0x00A13C60 (axis = C3DVector(0, 0, 1), angle =
//          RotationAngle), vector<pair<C3DVector,bool> >::_M_insert_overflow 0x006F3260 (tag homed in the dead `scale` slot).
// Layout: Ego_r.pdb CCombatRing (RotationAngle +0, Prongs +0x10) and CDefendingCombatantInfo::CProng (Blocked +0, Prong +1:
//          C3DVector is 1-aligned in this module -- modelled under pack(1) -- ProngBlockageTimer +0x10, POccupier +0x14).
// Model (2026-12-23): the local ring, prong and vector stand-ins replaced by engine/CDefendingCombatantInfo.h and stlport/fable_containers.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATRING_DEBUGPRONGVECTORS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
void CDefendingCombatantInfo::CCombatRing::DebugGetAllProngVectors(std::vector<std::pair<C3DVector, bool> >& prong_vectors, float scale) const
{
    for (std::vector<CProng>::const_iterator it = Prongs.begin(); it != Prongs.end(); ++it) {
        C3DVector prong = it->Prong;
        prong.Rotate(C3DVector(0, 0, 1), RotationAngle);
        C3DVector scaled = prong * scale;
        prong_vectors.push_back(std::pair<C3DVector, bool>(scaled, it->Blocked));
    }
}
