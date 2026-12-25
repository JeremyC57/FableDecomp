// CTCPerceiveThing::CTCPerceiveThing(CThing* parent) -- CTCBase(parent), the CTCPerceiveThing vtable, an empty perceived-thing intelligent pointer, every perception flag/radius cleared, FramesSinceDirectlyPerceivedThing = -1 and the update offset taken from the parent thing
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- PDef as a CDefPointer record with an inline ctor (the -1 store stays above it) and UpdateOffset assigned in the body (its `and edx,3` sinks below the radius stores)
// Leaf: ??0CTCPerceiveThing@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCPerceiveThing@@QAE@AAVCThing@@@Z).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007445E0, 128 bytes. Vtable 0x012688CC (CTCPerceiveThing, RTTI: slot 0 0x007462D0, slot 4
//   OnCreate 0x00744ED0); the member's vtable 0x01237F1C is CIntelligentPointer<CThing const>.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Layout (engine/CTCPerceiveThing.h, 0x58 bytes; modelled locally because the header flattens the CIntelligentPointer member
//   to a byte array): PerceivedThing +0x0c, DistanceFromPerceivedThingSquared +0x14, AwarenessTimer +0x18,
//   FramesSinceDirectlyPerceivedThing +0x1c, LastPerceivedPos +0x20 (C3DVector, left uninitialised), the eight flag bytes
//   +0x2c..+0x33, PDef +0x34, UpdateOffset +0x38, SoundRadius .. GiveUpChaseRadius +0x3c..+0x4c, PerceptionCombat +0x50,
//   FrameHitByPerceivedThing +0x54. UpdateOffset = (ParentThing word at +0x18) & 3 spreads the perception updates over 4 frames.
// Shape: init list in declaration order (also tried: body assignments in retail order; same instructions).
//   One shared zero register.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CThing { public:
    unsigned char _pad00[0x18];
    unsigned long m_uidLow;                     // +0x18 (low word of the thing's UID)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing const>, vtable 0x01237F1C
public:
    CIntelligentPointer() : CBaseIntelligentPointer() { SetPItem(0); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};
class CDefPointeeBase;
#include "engine/C3DVector.h"
class CPerceivedThingDef;
template <class T> class CDefPointer { public:          // CDefPointer<T const>: the def object pointer with its inline constructor (released by the out-of-line destructor)
    T* Object;
    CDefPointer() : Object(0) { }
};
class CTCPerceiveThing : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
 public:
    CIntelligentPointer<const CThing> PerceivedThing;         // +0x0c
    float     DistanceFromPerceivedThingSquared;// +0x14
    float     AwarenessTimer;                   // +0x18
    long      FramesSinceDirectlyPerceivedThing;// +0x1c
    C3DVector LastPerceivedPos;                 // +0x20
    bool      Perceiving;                       // +0x2c
    bool      LineOfSight;                      // +0x2d
    bool      ExtendedLineOfSight;              // +0x2e
    bool      IgnoreFOVLineOfSight;             // +0x2f
    bool      DirectAwareness;                  // +0x30
    bool      Smelt;                            // +0x31
    bool      Heard;                            // +0x32
    bool      SearchingForThingToPerceive;      // +0x33
    CDefPointer<const CPerceivedThingDef> PDef; // +0x34
    long      UpdateOffset;                     // +0x38
    float     SoundRadius;                      // +0x3c
    float     SightRadius;                      // +0x40
    float     ExtendedSightRadius;              // +0x44
    float     SmellRadius;                      // +0x48
    float     GiveUpChaseRadius;                // +0x4c
    bool      PerceptionCombat;                 // +0x50
    long      FrameHitByPerceivedThing;         // +0x54
    virtual ~CTCPerceiveThing();
    CTCPerceiveThing(CThing& parent);
};

CTCPerceiveThing::CTCPerceiveThing(CThing& parent) : CTCBase(parent)
    , DistanceFromPerceivedThingSquared(0), AwarenessTimer(0), FramesSinceDirectlyPerceivedThing(-1)
    , Perceiving(false), LineOfSight(false), ExtendedLineOfSight(false), IgnoreFOVLineOfSight(false), DirectAwareness(false)
    , Smelt(false), Heard(false), SearchingForThingToPerceive(false), PDef()
    , SoundRadius(0), SightRadius(0), ExtendedSightRadius(0), SmellRadius(0), GiveUpChaseRadius(0)
    , PerceptionCombat(false), FrameHitByPerceivedThing(0)
{
    UpdateOffset = ParentThing->m_uidLow & 3;
}