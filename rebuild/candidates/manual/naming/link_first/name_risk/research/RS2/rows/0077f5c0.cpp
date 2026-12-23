// CTCHeroCentreDoorMarker::~CTCHeroCentreDoorMarker() -- kill the door marker's live particle and clear the particle pointer, then destroy both intelligent pointers and the CTCBase part
// Leaf: ??1CTCHeroCentreDoorMarker
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077F5C0, length 141 bytes (+3 int3 padding). Vtable 0x0126B044.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times: the inline IsThingAlive pair, then Kill), CThing::Kill(bool)
// @ 0x004C9B80, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90 / ~CBaseIntelligentPointer
// @ 0x00A01C10, CTCBase::~CTCBase @ 0x00686830.
// Shape: `PParticle = CIntelligentPointer<CThing>(0);` builds a frame temporary (out-of-line base ctor, the CIntelligentPointer<CThing>
// vtable 0x01238C6C, SetPItem(0)), assigns it through the inline operator= (GetPItem, SetPItem) and destroys it (CIntelligentPointer has NO
// user dtor: an empty inline one would store the vtable before each base-dtor call); then the members PHeroCentre and PParticle are destroyed in reverse order.
// Layout (packed, Ego_r.pdb CTCHeroCentreDoorMarker 0x28): Radius +0x0c, DoorType +0x10, HeroInsideRadius +0x14,
// PParticle +0x15, PHeroCentre +0x1d (CIntelligentPointer<CThing>: vptr + item); CThing dead bit = bit 0 of +0x91.
#define FABLE_RETAIL_CTCBASE
#include "engine/CThing.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& o) { SetPItem(o.GetPItem()); return *this; }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
template <class P> inline bool IS_THING_ALIVE(const P& p) { return p.GetPItem() && !p.GetPItem()->IsDead(); }

#pragma pack(push, 1)
class CTCHeroCentreDoorMarker : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroCentreDoorMarker();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    // vtable 0x0126B044
public:
    float Radius;                               // +0x0c
    long  DoorType;                             // +0x10
    bool  HeroInsideRadius;                     // +0x14
    CIntelligentPointer<CThing> PParticle;      // +0x15
    CIntelligentPointer<CThing> PHeroCentre;    // +0x1d
};
#pragma pack(pop)

CTCHeroCentreDoorMarker::~CTCHeroCentreDoorMarker()
{
    if (IS_THING_ALIVE(PParticle)) {
        PParticle.GetPItem()->Kill(true);
        PParticle = CIntelligentPointer<CThing>(0);
    }
}