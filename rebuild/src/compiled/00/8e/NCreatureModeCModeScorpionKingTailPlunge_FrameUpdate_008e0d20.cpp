// NCreatureMode::CModeScorpionKingTailPlunge::FrameUpdate() -- base mode frame update; count the recovery timer down; at the
//   spike-decision frame lock the target position (the live target, pulled in to 6 units when closer than 6 in 2D; else 8 units
//   ahead of the creature) and reset the dust counter; at the spike frame Spike() and kill the dust trail; once recovered and the
//   animation has finished (empty queue or flag bit 1) Recover(); between the two frames slide the dust trail emitter one
//   frame-step from the tail towards the target
// Leaf: ?FrameUpdate@CModeScorpionKingTailPlunge
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: g_InvSqrtMantissaTable is GFastOneOverSqrtTable (?GFastOneOverSqrtTable@@3PAKA); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E0D20, 953 bytes (`ret`).
// Callees: CModeBase::FrameUpdate 0x0073AC50, CVectorMap::LowerBound 0x0040F020 (inline GetTC 0x5a, unchecked miss path),
//   CTCAnimationComplex::GetAnimation 0x0070B460, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0,
//   CThing::Kill 0x004C9B80, Spike 0x008DA0F0, Recover 0x008DF510 (makes TAIL_DUST_EFFECT), driver slots 30 (MoveTo) / 70 (GetForward).
// Data: the FastInvSqrt mantissa table 0x013CE558, floats 6.0 0x0125A2A0, 3.0 0x0122DED4, 0.5 0x0122F59C, 8.0 0x0125916C, 1.0 0x0122DED8.
// Layout: Ego_r.pdb CModeScorpionKingTailPlunge (packed, as the landed Spike 0x008DA0F0 / OnActivate 0x008D9E30); thing driver +0x60,
//   dead flag +0x91 bit 0; CAnimateThing queue begin/end +0x04/+0x08, flag byte +0x51.
// Shape: the near-target pull-in normalises the delta IN PLACE (forceinline Normalise, so the direction reuses delta's frame words);
//   the dust step is `delta / (float)frames` through an inline operator/ that multiplies by 1/s (fst + fmul st(2)); the dust
//   emitter's driver is read through a forceinline accessor so it lands in ecx before the push.
#include "fable_compiler.h"
#include <math.h>
extern unsigned long GFastOneOverSqrtTable[128];   // 0x013CE558
FABLE_FORCEINLINE float FastInvSqrt(float lengthSquared)
{
    unsigned long bits = *(unsigned long*)&lengthSquared;
    unsigned long estimate = (((0x17c - ((bits >> 23) & 0xff)) >> 1) << 23) |
                             (GFastOneOverSqrtTable[(bits >> 17) & 0x7f] << 15);
    float r = *(float*)&estimate;
    return (3.0f - r * r * lengthSquared) * r * 0.5f;
}
class C3DVector { public:
    float X, Y, Z;
    C3DVector() {}
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {}
    C3DVector operator+(const C3DVector& o) const { return C3DVector(X + o.X, Y + o.Y, Z + o.Z); }
    C3DVector operator-(const C3DVector& o) const { return C3DVector(X - o.X, Y - o.Y, Z - o.Z); }
    C3DVector operator*(float s) const { return C3DVector(X * s, Y * s, Z * s); }
    FABLE_FORCEINLINE void Normalise() { float inv = FastInvSqrt(X * X + Y * Y + Z * Z); X *= inv; Y *= inv; Z *= inv; }
    FABLE_FORCEINLINE C3DVector operator/(float s) const { return *this * (1.0f / s); }
    float GetLength2D() const { return sqrtf(X * X + Y * Y); }
};
FABLE_FORCEINLINE C3DVector ScaleRef(const C3DVector& v, const float& s) { return C3DVector(s * v.X, s * v.Y, s * v.Z); }
class CTCDriverBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void MoveTo(const C3DVector& position);   // slot 30 (+0x78)
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual C3DVector GetForward();   // slot 70 (+0x118)
};
class CAnimateThing { public:
    void* _vt;
    void* AnimBegin;                            // +0x04
    void* AnimEnd;                              // +0x08
    unsigned char _pad0c[0x51 - 0x0c];
    unsigned char Flags51;                      // +0x51 bit 1
};
class CTCAnimationComplex { public:
    CAnimateThing* GetAnimation();              // 0x0070B460
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char  _pad0[0x20];
    unsigned long  m_presentBits[9];            // +0x20
    CInterfaceMap  m_interfaces;                // +0x44
    unsigned char  _pad54[0xc];
    CTCDriverBase* PTCDriver;                   // +0x60
    unsigned char  _pad64[0x91 - 0x64];
    unsigned char  m_flags91;                   // +0x91 bit 0: dead
    const C3DVector& GetPos() const;       // 0x004C73D0
    void Kill(bool immediately);
    FABLE_FORCEINLINE CTCDriverBase* GetDriver() const { return PTCDriver; }                // 0x004C9B80
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        long type = interfaceType;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public: 
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};

struct CModeBase {
    virtual ~CModeBase();
    CThing* ParentThing;                        // +0x04
    unsigned char _pad08[0x14];
    void FrameUpdate();                         // 0x0073AC50
};
namespace NCreatureMode {
#pragma pack(push, 1)
class CModeScorpionKingTailPlunge : public CModeBase { public:
    unsigned char       _pad1c[0x68 - 0x1c];
    long                RecoveryCount;          // +0x68
    long                DustEffectCounter;      // +0x6c
    long                SpikeTime;              // +0x70
    long                SpikeDecisionTime;      // +0x74
    unsigned char       Filter[0xc];            // +0x78
    void*               PCreature;              // +0x84
    bool                bRecovering;            // +0x88
    C3DVector           TargetPos;              // +0x89
    C3DVector           TailPos;                // +0x95
    CIntelligentPointer<CThing> PTarget;           // +0xa1
    CIntelligentPointer<CThing> PTailEmitter;      // +0xa9
    CIntelligentPointer<CThing> PDustTrailEmitter; // +0xb1
    virtual void FrameUpdate();
    private:
    void Spike();
    public:
                               // 0x008DA0F0
    private:
    void Recover();
    public:
                             // 0x008DF510
};
#pragma pack(pop)

void CModeScorpionKingTailPlunge::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CTCAnimationComplex* animComplex = 0;
    if (ParentThing->HasTC(0x5a))
        animComplex = ParentThing->GetTC<CTCAnimationComplex>(0x5a);
    CAnimateThing* animation = animComplex->GetAnimation();
    if (RecoveryCount)
        --RecoveryCount;
    if (RecoveryCount == SpikeDecisionTime) {
        if (PTarget.GetPItem() && !(PTarget.GetPItem()->m_flags91 & 1)) {
            TargetPos = PTarget.GetPItem()->GetPos();
            C3DVector delta = TargetPos - ParentThing->GetPos();
            if (delta.GetLength2D() < 6.0f) {
                delta.Normalise();
                TargetPos = ParentThing->GetPos() + delta * 6.0f;
            }
        } else {
            TargetPos = ParentThing->GetPos() + ParentThing->PTCDriver->GetForward() * 8.0f;
        }
        DustEffectCounter = 0;
    } else if (RecoveryCount == SpikeTime) {
        Spike();
        if (PDustTrailEmitter.GetPItem() && !(PDustTrailEmitter.GetPItem()->m_flags91 & 1))
            PDustTrailEmitter.GetPItem()->Kill(true);
    } else if (RecoveryCount <= 0) {
        if (animation->AnimBegin == animation->AnimEnd || (animation->Flags51 & 2)) {
            Recover();
            return;
        }
    }
    if (RecoveryCount < SpikeDecisionTime && RecoveryCount > SpikeTime &&
        PDustTrailEmitter.GetPItem() && !(PDustTrailEmitter.GetPItem()->m_flags91 & 1)) {
        C3DVector step = (TargetPos - TailPos) / (float)(SpikeDecisionTime - SpikeTime);
        C3DVector position = PDustTrailEmitter.GetPItem()->GetPos() + step;
        PDustTrailEmitter.GetPItem()->GetDriver()->MoveTo(position);
    }
}
}