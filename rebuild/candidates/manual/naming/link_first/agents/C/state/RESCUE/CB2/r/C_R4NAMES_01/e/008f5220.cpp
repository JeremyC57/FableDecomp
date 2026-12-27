// CCreatureAction_SnapDragonFast::PerformAction() -- find the dragon's mouth dummy, drop it to the dragon's height and push it 1.5 units forward along the dragon's facing; create an obstruction (radius 1.5) there whose driver gets 1.5 and ignores the dragon; then create THING_EXPLOSION_JACK_DRAGON_BITE 2.5 units behind that point, looking at the dragon, and make the dragon its owner
// Leaf: ?PerformAction@CCreatureAction_SnapDragonFast@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5220, length 528 bytes, plain `ret` (virtual).
// Model: the landed CCreatureAction_SnapDragon::PerformAction 0x008F5060 (same callees and layout); the fast variant adds
//   `mouth += offset` before the obstruction, where `C3DVector offset = facing * 1.5f` is a NAMED local built by a
//   user copy constructor from the operator* temporary (the x87 sequence: three products, Z parked, X/Y/Z added in
//   place with popping `fadd [m] ; fstp [m]`; adding the operator* temporary directly keeps the Y product live --
//   `fld [Y] ; fadd st(1) ; fstp ; fstp st(0)`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::GetPos @ 0x004C73D0, CCharString @ 0x0099EBF0 /
//          @ 0x0099EAE0, CTCGraphicAppearance::GetDummyObject @ 0x004C08C0, physics slot 70 (+0x118) facing, obstruction
//          create @ 0x007FD4B0 (__fastcall), driver SetValue @ 0x007FD3D0, intelligent pointer @ 0x00A01B10 / 0x00A01B90 /
//          0x00A01C10, push_back @ 0x004AD520, CGameDefinitionManager::Get @ 0x0044C6B0, GetDefGlobalIndexFromName
//          @ 0x009AD410, thing create @ 0x0080C500 (__fastcall), SetOwner @ 0x0080CBF0. Globals: 1.5f 0x0125AADC, 2.5f 0x01241D68.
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
class CCreatureAction_SnapDragonFast : public CCreatureActionBase { public:
    virtual void PerformAction();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z (was ?SetOwner@CTCDriver41@@QAEXPAVCThing@@@Z)
//   0x007FD3D0 ?SetLifeTimeSeconds@CTCDPhysicalObstruction@@QAEXM@Z (was ?SetValue@CTCDriverED@@QAEXM@Z)
class CTCDExplosion { public: void SetThingAsImmune(CThing&);
    static CThing* __fastcall Create(long defIndex, const C3DVector& position, const C3DVector& lookAt); };   // 0x0080C500
class CTCDPhysicalObstruction { public: void SetLifeTimeSeconds(float);
    static CThing* __fastcall Create(const C3DVector& start, const C3DVector& end, float radius); };   // 0x007FD4B0
void CCreatureAction_SnapDragonFast::PerformAction()
{
    C3DVector mouth = GetCreature()->GetPos();
    CRightHandedSet orientation;
    GetCreature()->GetDummyObject("DRAGON_MOUTH_DUMMY", &mouth, &orientation);
    mouth.Z = GetCreature()->GetPos().Z;
    C3DVector offset = GetCreature()->GetPhysics()->GetFacing() * 1.5f;
    mouth += offset;
    CThing* obstruction = CTCDPhysicalObstruction::Create(mouth, GetCreature()->GetPos(), 1.5f);
    if (obstruction) {
        CTCDriverED* driver = 0;
        if (obstruction->HasTC(0xed))
            driver = (CTCDriverED*)obstruction->PTCDriver;
        reinterpret_cast<CTCDPhysicalObstruction*>(driver)->SetLifeTimeSeconds(1.5f);
        driver->IgnoredThings.push_back(CIntelligentPointer<CThing>(GetCreature()));
    }
    long explosion = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("THING_EXPLOSION_JACK_DRAGON_BITE");
    C3DVector position = mouth - GetCreature()->GetPhysics()->GetFacing() * 2.5f;
    CThing* bite = CTCDExplosion::Create(explosion, position, GetCreature()->GetPos());
    if (bite) {
        CTCDriver41* driver;
        if (bite->HasTC(0x41))
            driver = (CTCDriver41*)bite->PTCDriver;
        reinterpret_cast<CTCDExplosion*>(driver)->SetThingAsImmune(*(GetCreature()));
    }
}