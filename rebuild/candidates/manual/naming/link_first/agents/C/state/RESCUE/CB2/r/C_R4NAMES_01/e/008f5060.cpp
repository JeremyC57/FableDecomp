// CCreatureAction_SnapDragon::PerformAction() -- find the dragon's mouth dummy; at that point (at the dragon's height) create
// an obstruction (radius 1.5) whose driver gets 1.5 and ignores the dragon; then create THING_EXPLOSION_JACK_DRAGON_BITE
// 2.5 units behind the mouth along the dragon's facing, looking at the dragon, and make the dragon its owner
// Leaf: ?PerformAction@CCreatureAction_SnapDragon@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Layout: CThing interface bitset +0x20, PTCDriver +0x5c (the cached driver component), physics +0x60, graphic appearance
//   +0x64; the 0xED driver's ignore list (vector<CIntelligentPointer<CThing>>) at +0x2c.
// Shape: the dummy lookup goes through an inline CThing wrapper (so the name temporary and GetPItem run before the six
//   pushes); operator* / operator- are the constructor forms.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);  // 0x0099EBF0
    ~CCharString();                                   // 0x0099EAE0
};
struct CPhysicsBody {                                 // the thing's physics body at +0x60
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF10(6)
    virtual C3DVector GetFacing() const;              // slot 70 (+0x118)
};
namespace NGraphicAppearance { class CTCGraphicAppearance { public:
    bool GetDummyObject(const CCharString& name, long index, unsigned long flags, C3DVector& position,
                        CRightHandedSet& orientation, float scale) const;   // 0x004C08C0
}; }
class CTCBase;
class CThing {
public:
    unsigned char  _pad00[0x20];
    unsigned long  m_presentBits[9];                  // +0x20 interface-present bitset
    unsigned char  _pad44[0x5c - 0x44];
    CTCBase*       PTCDriver;                         // +0x5c (the cached driver component)
    CPhysicsBody*  PhysicsBody;                       // +0x60
    NGraphicAppearance::CTCGraphicAppearance* GraphicAppearance;          // +0x64
    CPhysicsBody* GetPhysics() const { return PhysicsBody; }
    const C3DVector& GetPos() const;             // 0x004C73D0
    bool GetDummyObject(const CCharString& name, C3DVector* position, CRightHandedSet* orientation)
    {
        return GraphicAppearance->GetDummyObject(name, 0, 0, *position, *orientation, 1.0f);
    }
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
};
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
class CThing;
#include "engine/CIntelligentPointer.h"
// The local CThing model has no base class, so the item is handed over by a cast (the shared body converts to the base).
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* item) { SetPItem((CBaseObject*)item); }   // 0x004A96F0
struct CTCDriverED {                                  // driver of interface 0xED (the obstruction)
    unsigned char _pad00[0x2c];
    std::vector<CIntelligentPointer<CThing> > IgnoredThings;          // +0x2c
};
struct CTCDriver41 {                                  // driver of interface 0x41
};
   // 0x007FD4B0
   // 0x0080C500
class CDefinitionManager { public:
    long GetDefGlobalIndexFromName(const CCharString& name) const;   // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager { public:
    static CGameDefinitionManager& __fastcall Get();             // 0x0044C6B0
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _pad04[4];
    CBaseIntelligentPointer PCreature;                // +0x08
    CThing* GetCreature() const { return ((CThing*)PCreature.GetPItem()); }
};
class CCreatureAction_SnapDragon : public CCreatureActionBase { public:
    virtual void PerformAction();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z (was ?SetOwner@CTCDriver41@@QAEXPAVCThing@@@Z)
//   0x007FD3D0 ?SetLifeTimeSeconds@CTCDPhysicalObstruction@@QAEXM@Z (was ?SetValue@CTCDriverED@@QAEXM@Z)
// Naming (NF481 gen): 0x007FD4B0 ?Create@CTCDPhysicalObstruction@@SIPAVCThing@@ABVC3DVector@@0M@Z (was ?CreateObstruction@@YIPAVCThing@@PBVC3DVector@@0M@Z, STATIC); 0x0080C500 ?Create@CTCDExplosion@@SIPAVCThing@@JABVC3DVector@@0@Z (was ?CreateThing@@YIPAVCThing@@JPBVC3DVector@@0@Z, STATIC)
class C3DVector;  // NF481: forward declaration
class CTCDExplosion { public: void SetThingAsImmune(CThing&); public: static CThing * __fastcall Create(long, C3DVector const &, C3DVector const &);  /* NF481: PDB member added to the row's model */ };
class CTCDPhysicalObstruction { public: void SetLifeTimeSeconds(float); public: static CThing * __fastcall Create(C3DVector const &, C3DVector const &, float);  /* NF481: PDB member added to the row's model */ };
void CCreatureAction_SnapDragon::PerformAction()
{
    C3DVector mouth = GetCreature()->GetPos();
    CRightHandedSet orientation;
    GetCreature()->GetDummyObject("DRAGON_MOUTH_DUMMY", &mouth, &orientation);
    mouth.Z = GetCreature()->GetPos().Z;
    CThing* obstruction = CTCDPhysicalObstruction::Create(*(&mouth), *(&GetCreature()->GetPos()), 1.5f);
    if (obstruction) {
        CTCDriverED* driver = 0;
        if (obstruction->HasTC(0xed))
            driver = (CTCDriverED*)obstruction->PTCDriver;
        reinterpret_cast<CTCDPhysicalObstruction*>(driver)->SetLifeTimeSeconds(1.5f);
        driver->IgnoredThings.push_back(CIntelligentPointer<CThing>(GetCreature()));
    }
    long explosion = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("THING_EXPLOSION_JACK_DRAGON_BITE");
    C3DVector position = mouth - GetCreature()->GetPhysics()->GetFacing() * 2.5f;
    CThing* bite = CTCDExplosion::Create(explosion, *(&position), *(&GetCreature()->GetPos()));
    if (bite) {
        CTCDriver41* driver;
        if (bite->HasTC(0x41))
            driver = (CTCDriver41*)bite->PTCDriver;
        reinterpret_cast<CTCDExplosion*>(driver)->SetThingAsImmune(*(GetCreature()));
    }
}