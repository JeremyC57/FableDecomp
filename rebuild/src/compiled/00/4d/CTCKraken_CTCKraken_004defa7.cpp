// CTCKraken::CTCKraken(CThing* parent) -- Kraken boss component: CTCBase(parent), a null def pointer, five null intelligent pointers, empty explosion and tentacle lists, cleared strike state, phase and mode 0
// Leaf: ??0CTCKraken@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCKraken@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEFA7, length 144 bytes (frame-pointer, size-optimised module).
// Label correction: the catalog's "CTCDPhysicalObstruction::CTCDPhysicalObstruction" is propagated and wrong: the vtable stored,
// 0x01241B94, is CTCKraken's (rtti-vtables.tsv), and the stores fit Ego_r.pdb CTCKraken with retail 4-byte lists.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (x5, then the
// CIntelligentPointer<CThing> vtable 0x01238C6C held in edi), list<CIntelligentPointer<CThing> >::list(const allocator&) @ 0x004B8920
// (x2, out of line).
// Layout (retail): PKrakenDef +0xC, PChamber +0x10, PCentreMarker +0x18, PTarget +0x20, PHeadEffect +0x28, ExplosionList +0x30,
// PBeamWeaponEffect +0x34, DelayBeforeBeam +0x3C, PTCBoss +0x40, Tentacles +0x44, AttackingTentacleIterator +0x48,
// TentacleStrikeCounter +0x4C, TentacleReadyToStrike +0x50, HeadTrackTarget +0x51, HeadHasBeenHit +0x52, LastStrikeTick +0x54,
// KillBeamCounter +0x58, ReturnHeadToWater +0x5C, Phase +0x60, Mode +0x64.
// Shape: `optimize("s")` with frame pointers (`optimize("y", off)`): the lists' default `allocator()` argument is an empty temporary
// homed in the top byte of the dead parent-argument slot (`lea eax,[ebp+0Bh]`); one ebx zero register.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; enum ETCInterfaceType;
struct CThingPointerAllocator {                 // std::allocator<CIntelligentPointer<CThing> > (empty)
    CThingPointerAllocator() {}
};
struct CThingPointerList {                      // list<CIntelligentPointer<CThing> > (retail: one sentinel pointer)
    void* _M_node;
    CThingPointerList(const CThingPointerAllocator& allocator = CThingPointerAllocator());   // 0x004B8920
};
struct CDefPointer_CKrakenDef {
    const void* m_pDef;
    CDefPointer_CKrakenDef() : m_pDef(0) {}
};
class CTCBoss;
class CTCKraken : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCKraken();   // 0x004E1437, called by the deleting destructor 0x004E141B
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void OnDie();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
public:
    CDefPointer_CKrakenDef PKrakenDef;          // +0x0c
    CIntelligentPointer<CThing> PChamber;          // +0x10
    CIntelligentPointer<CThing> PCentreMarker;     // +0x18
    CIntelligentPointer<CThing> PTarget;           // +0x20
    CIntelligentPointer<CThing> PHeadEffect;       // +0x28
    CThingPointerList ExplosionList;            // +0x30
    CIntelligentPointer<CThing> PBeamWeaponEffect; // +0x34
    long DelayBeforeBeam;                       // +0x3c
    CTCBoss* PTCBoss;                           // +0x40
    CThingPointerList Tentacles;                // +0x44
    void* AttackingTentacleIterator;            // +0x48
    long TentacleStrikeCounter;                 // +0x4c
    bool TentacleReadyToStrike;                 // +0x50
    bool HeadTrackTarget;                       // +0x51
    bool HeadHasBeenHit;                        // +0x52
    long LastStrikeTick;                        // +0x54
    long KillBeamCounter;                       // +0x58
    bool ReturnHeadToWater;                     // +0x5c
    long Phase;                                 // +0x60 EKrakenBossPhase
    long Mode;                                  // +0x64 EKrakenMode
    CTCKraken(CThing& parent);
};

CTCKraken::CTCKraken(CThing& parent)
    : CTCBase(parent)
    , TentacleStrikeCounter(0)
    , TentacleReadyToStrike(false)
    , HeadTrackTarget(false)
    , HeadHasBeenHit(false)
    , LastStrikeTick(0)
    , KillBeamCounter(0)
    , Phase(0)
    , Mode(0)
{
}

#pragma optimize("", on)   // the copy of CIntelligentPointer<T>'s deleting destructor gets the setting that Fable.exe has for it; the function above is not affected
