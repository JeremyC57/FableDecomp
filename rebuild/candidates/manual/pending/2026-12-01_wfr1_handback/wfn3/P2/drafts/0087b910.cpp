// NCameraModes::CTrack::UpdateDesiredPos(C3DVector& desired) -- move a quarter of the way from the current track fraction towards the track point nearest the target's camera point, and output the track position there
// Leaf: ?UpdateDesiredPos@CTrack@NCameraModes@@UAEXAAVC3DVector@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087B910, length 210 bytes (`ret 4`; 224 with padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0
// (the inlined GetInterface for type 0x3f), the component's slot 28 (+0x70, kind), NShape::CTrack::GetTrackPosNearest
// @ 0x00760DA0, the mode's member @ 0x0084D080, NShape::CTrack::GetTrackPosAtLengthFraction @ 0x00760C40 (hidden pointer).
// Constants: 0x0122DED4 = 3.0f, 0x0123078C = 0.25f.
// Layout: Ego_r.pdb NCameraModes::CTrack (0xf0) less 0x24 as the landed neighbour CFixedDolly::OnInitLeaf 0x0087B6F0:
// target intelligent pointer +0xa4, PTrack +0xc0, CurrentFractionAlongTrack +0xc4, ZTargeting +0xc8.
// Shape: the landed CFixedDolly out-parameter GetInterface (uninitialised out pointer; the absent and wrong-kind paths read
// garbage from a dead slot); the kind check REASSIGNS the component (`if (kind != 3) comp = fallback;` keeps it in esi --
// the CFixedDolly ternary selects into a second register); the blended fraction is a named float kept across the member call.
// wfn2 WN2C (2026-12-01): the row-local NCameraModes::CTrack (own vptr, unrelated to CBase) moved onto engine/NCameraModes_CBase.h
//   (opt-ins as the landed sibling CTrack::GoBehindPlayer 0x0087B820: CTrack : CCameraPointModeBase : CBase, PCameraPoint +0xa4,
//   PTrack +0xc0, CurrentFractionAlongTrack +0xc4, ZTargeting +0xc8), so the 0x0084D080 call binds the inherited protected const
//   Ego_r / FableWin ?GetCamTools@CBase@NCameraModes@@IBEABVCTools@2@XZ (was the stand-in Refresh_0084d080; the result is unused).
// wfn3 WN3B (2026-12-01, RN-W2C-1 ruled yes): landed with the LOCAL_CLASS CCameraPointModeBase line of the sibling 0x0087B820 (no engine
//   header for NCameraModes::CCameraPointModeBase / CTrack: HEADER_QUEUE F-WN2-CCameraPointModeBase). UpdateDesiredPos is declared
//   virtual in the row-local CTrack, as both PDBs spell it (...@@UAEXAAVC3DVector@@@Z; was ...@@QAEX...): the vptr comes from CBase, so
//   sizeof and every offset stay; the row calls no slot of CTrack.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
class CTCBase;
#include "engine/C3DVector.h"
namespace NShape {
class CTrack { public:
    // NF120 (PRIORITY q4952): both const, references (Ego_r.pdb / FableWin.pdb; were non-const, pointers)
    void GetTrackPosNearest(const C3DVector& pos, C3DVector& nearest, float& fraction) const;   // 0x00760DA0
    C3DVector GetTrackPosAtLengthFraction(float fraction) const;                             // 0x00760C40
};
}

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual long GetKind() const;                 // slot 28 (+0x70)
    CThing*       m_pThing;                 // +0x04
    unsigned char _pad08[0x48 - 0x08];
    C3DVector     m_position;               // +0x48 (descriptive: the camera-point position)
    bool IsShapeKnown_00761b50(NShape::CTrack** shapeSlot);   // 0x00761B50 (manifest "Map_FindByKey", descriptive)
};

class CBaseObject;
class CBaseObjectPointer;
#include "engine/NCameraModes_CBase.h"
#include "engine/CIntelligentPointer.h"


namespace NCameraModes {
class CCameraPointModeBase : public CBase {
public:
    virtual float GetDefaultFOV() const;
protected:
    CIntelligentPointer<const CThing> PCameraPoint;                 // +0xa4
    C3DVector Pos;                                                  // +0xac
    float FOV;                                                      // +0xb8
    bool CutInto;                                                   // +0xbc
    bool CutOutOf;                                                  // +0xbd
};
class CTrack : public CCameraPointModeBase {
public:
    virtual void UpdateDesiredPos(C3DVector& desired);              // Ego_r.pdb / FableWin.pdb ?UpdateDesiredPos@CTrack@NCameraModes@@UAEXAAVC3DVector@@@Z (virtual)
protected:
    NShape::CTrack*         PTrack;                     // +0xc0
    float                   CurrentFractionAlongTrack;  // +0xc4
    bool                    ZTargeting;                 // +0xc8
};
}

void NCameraModes::CTrack::UpdateDesiredPos(C3DVector& desired)
{
    const CTCBase* pComponent;
    PCameraPoint.Get()->PeekTC(TCI_CAMERA_POINT, &pComponent);
    CTCBase* pFallback;
    if (pComponent->GetKind() != 3)
        pComponent = pFallback;
    C3DVector nearest;
    float nearestFraction;
    PTrack->GetTrackPosNearest(pComponent->m_position, nearest, nearestFraction);
    float fraction = (CurrentFractionAlongTrack * 3.0f + nearestFraction) * 0.25f;
    const CTools& tools = GetCamTools();   // the retail call; the accessor result is unused
    CurrentFractionAlongTrack = fraction;
    desired = PTrack->GetTrackPosAtLengthFraction(fraction);
    ZTargeting = false;
}