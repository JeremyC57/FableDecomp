// CTCNymph::StartFlyingAround(long fadeTime) -- unless already flying: look up the INLIMBO special effect, take the start position from the appearance's DUMMY_CENTRE dummy (or the thing's position), kill any old effect and spawn the limbo effect attached at DUMMY_CENTRE, then start the fade counter and hide the owner
// Leaf: ?StartFlyingAround@CTCNymph@@QAEXJ@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080F5E0, 656 bytes, `ret 4`.
#include "fable_compiler.h"
#include "engine/CTCBase.h"

// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its shared body visible and out of line (pick-any).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/C3DVector.h"


namespace NGraphicAppearance { class CTCGraphicAppearance; }
class CTCBaseComponent;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CInterfaceBits {                                     // bitset<> at CThing+0x20
    unsigned long _M_w[9];
    bool test(unsigned long pos) const { return (_M_w[pos / 32] & (1ul << (pos % 32))) != 0; }
};
class CThing { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void SetVisible(bool visible);                  // slot 28 (+0x70)
    unsigned char _pad04[0x20 - 0x04];
    CInterfaceBits present;                                 // +0x20
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned char _pad54[0x10];
    NGraphicAppearance::CTCGraphicAppearance* GraphicAppearance;         // +0x64
    NGraphicAppearance::CTCGraphicAppearance* GetGraphicAppearance() const { return GraphicAppearance; }
    unsigned char _pad68[0x70 - 0x68];
    CDefClassBase* PDef;                                    // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Flags91;                                  // +0x91 (bit 0: dead)
    unsigned char _pad92[0xbc - 0x92];
    unsigned char FlagsBC;                                  // +0xbc
    void Kill(bool removeNow);                              // 0x004C9B80
    bool GetDummyObject(const CCharString& name, C3DVector* position, class CRightHandedSet* orientation);
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (present.test(interfaceType)) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    const C3DVector& GetPos() const;                   // 0x004C73D0
};



class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    bool GetDummyObject(const CCharString& name, long index, unsigned long flags, C3DVector& position,
                        CRightHandedSet& orientation, float scale) const;   // 0x004C08C0
};
}
inline bool CThing::GetDummyObject(const CCharString& name, C3DVector* position, CRightHandedSet* orientation)
{
    return GraphicAppearance->GetDummyObject(name, 0, 0, *position, *orientation, 1.0f);
}
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long effect, const C3DVector& position, bool attached);   // 0x006E0880
    void AttachToThing(CThing& thing, long mode, const CCharString& bone, long flags, float offset);   // 0x006E0BE0
};

#pragma pack(push, 1)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01238C6C
    CIntelligentPointer(T* item) { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        CThing* item = other.GetPItem();
        SetPItem(item);
        return *this;
    }
    bool IsAlive() const { return GetPItem() && !(GetPItem()->Flags91 & 1); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
#pragma pack(pop)

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CNymphDef { public:
    unsigned char _pad00[0x4c];
    float FadeOutTime;                                      // +0x4c
};
class CTCNymph : public CTCBase { public:
    const CNymphDef* PDef;                                  // +0x0c
    C3DVector PointToFlyAround;                             // +0x10
    float EffectHeightOffset;                               // +0x1c
    C3DVector InitialPos;                                   // +0x20
    unsigned char _pad2c[0x40 - 0x2c];
    bool FlyingAround;                                      // +0x40
    CIntelligentPointer<CThing> PEffect;                    // +0x41
    unsigned char _pad49[0x5b - 0x49];
    bool HasBeenInLimbo;                                    // +0x5b
    unsigned char _pad5c[0x60 - 0x5c];
    long FadeCounter;                                       // +0x60
    long TotalFadeTime;                                     // +0x64
    protected:
    void PickNewTargetPos();
    public:
                                // 0x0080F270
    void StartFlyingAround(long fadeTime);
};

void CTCNymph::StartFlyingAround(long fadeTime)
{
    long effect = 0;
    if (FlyingAround)
        return;
    CDefPointer<const CSpecialEffectsDef> effects;
    effect = 0;
    const CDefClassBase* thingDef = ParentThing->PDef;
    thingDef->GetSubDef(&effects) && effects->GetEffectFromString("INLIMBO", effect);
    {
        CRightHandedSet orientation;
        bool notFound = !ParentThing->GetGraphicAppearance()->GetDummyObject("DUMMY_CENTRE", 0, 0, InitialPos, orientation, 1.0f);
        if (notFound)
            InitialPos = ParentThing->GetPos();
    }
    PointToFlyAround = InitialPos;
    EffectHeightOffset = InitialPos.Z - ParentThing->GetPos().Z;
    if (PEffect.IsAlive()) {
        PEffect.GetPItem()->Kill(true);
        PEffect = CIntelligentPointer<CThing>(0);
    }
    PEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, PointToFlyAround, true));
    if (PEffect.IsAlive()) {
        CTCDParticleEmitter* emitter = 0;
        PEffect.GetPItem()->GetInterface(&emitter, 0x4b);
        emitter->AttachToThing(*ParentThing, 0xa, "DUMMY_CENTRE", 0, 0.0f);
        FlyingAround = true;
        if (fadeTime == -1)
            fadeTime = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeOutTime);
        FadeCounter = TotalFadeTime = fadeTime;
        ParentThing->FlagsBC &= 0xfa;
        if (FadeCounter == 0) {
            PickNewTargetPos();
            ParentThing->SetVisible(false);
        }
    }
    HasBeenInLimbo = true;
}
