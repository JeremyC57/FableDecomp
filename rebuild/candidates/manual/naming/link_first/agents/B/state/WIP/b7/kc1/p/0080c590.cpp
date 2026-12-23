// CTCDExplosion::UpdateExplosiveAdditionalImpulse() -- push the things the explosion has hit: for a ringed (dynamic) explosion the ones between the current ring's inner and outer radius, otherwise along the start/end line
// Leaf: ?UpdateExplosiveAdditionalImpulse@CTCDExplosion@@AAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: 0080ebe0: ?TransformHitThings@@YI?AUCBackInserter@@PAUCBaseIntelligentPointer@@0U1@UCGetPItem@@@Z -> ?TransformHitThings@@YI?AUCBackInserter@@PAVCBaseIntelligentPointer@@0U1@UCGetPItem@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080C590, 305 bytes (+ int3 padding), plain `ret`.
// Callees: CThing::GetPos @ 0x004C73D0, the hit-thing transform into a local vector<CThing*> @ 0x0080EBE0, the ring
//   impulse for_each @ 0x0080E530 and the line impulse for_each @ 0x0080E5D0 (all three with first/last in ecx/edx and the
//   functor by value on the stack: modelled `__fastcall`), free @ 0x00BFEA14. Constant 0.0f @ 0x0122DEDC.
// Layout: Ego_r.pdb CTCDExplosion (retail 12-byte vectors): ParentThing +0x04, DamageRadius +0x0c, StartPos +0x20, EndPos +0x2c,
//   PExplosionDef +0x38, CurrentExplosionRing +0x50, HitThings +0x54; CExplosionDef ring vector (16-byte entries, radius first)
//   +0x58.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "stlport/fable_containers.h"             // std::vector, std::back_insert_iterator
#include "engine/C3DVector.h"
#include "engine/CThing.h"
namespace std {
template <class _InputIter, class _OutputIter, class _UnaryOperation>
_OutputIter __fastcall transform(_InputIter first, _InputIter last, _OutputIter result, _UnaryOperation opr);   // 0x0080EBE0
}
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#include "engine/tcd_explosion_filters.h"         // CGetThingFromIntelligentPointer
namespace {                                     // file-local in Ego_r.pdb
class CThingFilter_IsThrownByExplosion { public: CThingFilter_IsThrownByExplosion() { } bool operator()(CThing* thing) const; };
}
#include "engine/CApplyAdditionalExplosiveImpulseIfInsideRing.h"       // 20 bytes
inline CApplyAdditionalExplosiveImpulseIfInsideRing::CApplyAdditionalExplosiveImpulseIfInsideRing(const C3DVector& centre, float inner, float outer)
    : BasePosition(centre), InnerRadius(inner), OuterRadius(outer) { }     // expanded in retail
class CApplyAdditionalExplosiveImpulseIfInsideSmearedLine { public:   // 28 bytes
    C3DVector Start;
    C3DVector End;
    float     Radius;
    CApplyAdditionalExplosiveImpulseIfInsideSmearedLine(const C3DVector& start, const C3DVector& end, float radius) : Start(start), End(end), Radius(radius) { }
};
template <class _InputIter, class _Predicate, class _Function>
void __fastcall ForEachIf(_InputIter first, _InputIter last, _Predicate pred, _Function f);   // 0x0080E530 (Ring), 0x0080E5D0 (SmearedLine)
struct SRing { float Radius; float _pad[3]; };
struct CRingVector {
    SRing* _M_start;
    SRing* _M_finish;
    SRing* _M_end_of_storage;
    bool empty() const { return _M_start == _M_finish; }
    unsigned long size() const { return _M_finish - _M_start; }
};
class CExplosionDef { public:
    unsigned char _pad00[0x58];
    CRingVector Rings;                          // +0x58
};
class CTCDExplosion { public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04 (CTCBase)
    unsigned char _pad08[0x0c - 0x08];
    float DamageRadius;                         // +0x0c
    unsigned char _pad10[0x20 - 0x10];
    C3DVector StartPos;                         // +0x20
    C3DVector EndPos;                           // +0x2c
    const CExplosionDef* PExplosionDef;         // +0x38
    unsigned char _pad3c[0x50 - 0x3c];
    long CurrentExplosionRing;                  // +0x50
    CIntelligentPointer<CThing>* HitThings_first;   // +0x54
    CIntelligentPointer<CThing>* HitThings_last;    // +0x58
    CIntelligentPointer<CThing>* HitThings_end;     // +0x5c
    private:
    void UpdateExplosiveAdditionalImpulse();
    public:
};

void CTCDExplosion::UpdateExplosiveAdditionalImpulse()
{
    float damageRadius = DamageRadius;
    const C3DVector& pos = ParentThing->GetPos();
    std::vector<CThing*> things;
    std::transform(HitThings_first, HitThings_last, std::back_insert_iterator<std::vector<CThing*> >(things), CGetThingFromIntelligentPointer());
    const CExplosionDef* def = PExplosionDef;
    if (!def->Rings.empty()) {
        long ring = CurrentExplosionRing;
        float inner = (ring >= 0 && (unsigned long)ring < def->Rings.size() && ring != 0) ? damageRadius + def->Rings._M_start[ring - 1].Radius : 0.0f;
        float outer = (ring >= 0 && (unsigned long)ring < def->Rings.size()) ? damageRadius + def->Rings._M_start[ring].Radius : 0.0f;
        ForEachIf(things.begin(), things.end(), CThingFilter_IsThrownByExplosion(), CApplyAdditionalExplosiveImpulseIfInsideRing(pos, inner, outer));
    } else {
        ForEachIf(things.begin(), things.end(), CThingFilter_IsThrownByExplosion(), CApplyAdditionalExplosiveImpulseIfInsideSmearedLine(StartPos, EndPos, damageRadius));
    }
}