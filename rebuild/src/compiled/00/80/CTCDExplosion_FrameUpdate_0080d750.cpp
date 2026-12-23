// CTCDExplosion::FrameUpdate() -- run the dynamic explosion (or trigger the static one once), update the additional impulse, drop the emitters whose thing has gone, then kill the explosion thing when the dynamic explosion has finished / the emitters are gone / the life timer runs out
// Leaf: ?FrameUpdate@CTCDExplosion@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080D750, 243 bytes, plain `ret`.
// Callees: UpdateDynamicExplosion @ 0x0080D300, CreateStaticExplosion @ 0x0080D0B0, UpdateHitThings(const C3DVector&, const
//   C3DVector&) @ 0x0080CD40, UpdateExplosiveAdditionalImpulse @ 0x0080C590, CBaseIntelligentPointer ctor @ 0x00A01B10 /
//   GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C),
//   remove_if over the emitter vector @ 0x0080E2F0 (first/last in ecx/edx, the 8-byte predicate by value: modelled
//   `__fastcall`; manifest "ExplosionFilter_RemoveMatchingElement"), vector::erase(first, last) @ 0x0080E4E0 (manifest
//   "std_vector_CopyAssign" is propagated), IsDynamicExplosionFinished @ 0x0080C350, CThing::Kill(bool) @ 0x004C9B80.
// Layout: Ego_r.pdb CTCDExplosion: ParentThing +0x04, ExplosionLifeTimer +0x1c, StartPos +0x20, EndPos +0x2c,
//   PExplosionDef +0x38, CreatedEmitter +0x3c, NeedToTriggerExplosion +0x3d, Emitters (vector<pair<CIntelligentPointer<
//   CThing>, long> >, retail 12 bytes) +0x40; CExplosionDef's dynamic ring vector at +0x58/+0x5c (descriptive).
// Shape: `Emitters.erase(remove_if(begin, end, CIsFirstElementEqualTo(CIntelligentPointer<CThing>(0))), end)` in one statement:
//   the outer end() read first, the intelligent-pointer temporary built in the frame and copied into the by-value predicate
//   argument, destroyed after the erase; the first ring test reads begin/end directly, the second goes through the def
//   vector's inline empty() (`add eax,58h` forms its `this`); the kill tail is early returns (a ternary on CreatedEmitter
//   materialises sete/movzx), the emitters' emptiness through Emitters.empty() (addressed off the erase's edi).
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

typedef std::pair<CIntelligentPointer<CThing>, long> SEmitter;   // 12 bytes
namespace {
class CIsFirstElementEqualTo { public:          // remove_if predicate (file-local in Ego_r.pdb): the emitter's thing equals the held pointer
    CIntelligentPointer<CThing> Value;
    CIsFirstElementEqualTo(const CIntelligentPointer<CThing>& value) : Value(value) { }
};
}
namespace std {
template <class _ForwardIter, class _Predicate>
_ForwardIter __fastcall remove_if(_ForwardIter first, _ForwardIter last, _Predicate pred);   // 0x0080E2F0
}
struct CEmitterVector {                         // STLport vector (12 bytes)
    SEmitter* _M_start;
    SEmitter* _M_finish;
    SEmitter* _M_end_of_storage;
    SEmitter* begin() const { return _M_start; }
    SEmitter* end() const { return _M_finish; }
    bool empty() const { return _M_start == _M_finish; }
    SEmitter* erase(SEmitter* first, SEmitter* last);   // 0x0080E4E0
};
struct CRingVector {                            // STLport vector (12 bytes)
    void* _M_start;
    void* _M_finish;
    void* _M_end_of_storage;
    bool empty() const { return _M_start == _M_finish; }
};
class CExplosionDef { public:
    unsigned char _pad00[0x58];
    CRingVector DynamicRings;                   // +0x58
    bool IsDynamic() const { return DynamicRings._M_start != DynamicRings._M_finish; }
};
// NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
// define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDExplosion stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"

class CTCDExplosion : public CTCDriverBase  { public:
    float DamageRadius;                         // +0x0c
    float PhysicsRadius;                        // +0x10
    float MaxDamage;                            // +0x14
    long  FireDamage;                           // +0x18
    long  ExplosionLifeTimer;                   // +0x1c
    C3DVector StartPos;                         // +0x20
    C3DVector EndPos;                           // +0x2c
    const CExplosionDef* PExplosionDef;         // +0x38 CDefPointer<CExplosionDef const>
    bool  CreatedEmitter;                       // +0x3c
    bool  NeedToTriggerExplosion;               // +0x3d
    CEmitterVector Emitters;                    // +0x40
    private:
    void UpdateDynamicExplosion();              // 0x0080D300 (Ego_r.pdb ?UpdateDynamicExplosion@CTCDExplosion@@AAEXXZ, private; WN2B wfn2: was public)
    public:
    private:
    void CreateStaticExplosion();
    public:
               // 0x0080D0B0
    private:
    void UpdateHitThings(const C3DVector& start, const C3DVector& end);
    public:
   // 0x0080CD40
    private:
    void UpdateExplosiveAdditionalImpulse();
    public:
    // 0x0080C590
    private:
    bool IsDynamicExplosionFinished() const;
    public:
          // 0x0080C350
    void FrameUpdate();
};

void CTCDExplosion::FrameUpdate()
{
    if (PExplosionDef->IsDynamic())
        UpdateDynamicExplosion();
    else if (NeedToTriggerExplosion) {
        CreateStaticExplosion();
        UpdateHitThings(StartPos, EndPos);
        NeedToTriggerExplosion = false;
    }
    UpdateExplosiveAdditionalImpulse();
    Emitters.erase(std::remove_if(Emitters.begin(), Emitters.end(), CIsFirstElementEqualTo(CIntelligentPointer<CThing>(0))), Emitters.end());
    if (!PExplosionDef->DynamicRings.empty()) {
        if (IsDynamicExplosionFinished())
            ParentThing->Kill(true);
        return;
    }
    if (CreatedEmitter) {
        if (!Emitters.empty())
            return;
    } else if (--ExplosionLifeTimer != 0)
        return;
    ParentThing->Kill(true);
}