// NScript::CQ_HeroSoulsBriarScript::CHSB_MagicBarrier::Main() -- Briar Rose's magic barrier in Hero Souls: register a thing-alive filter, raise the two forcefield idle effects facing the shrine centre, re-raise them whenever both have gone until Briar is killed, then remove them, play the two "off" effects facing the centre and remove Me
// Leaf: ?Main@CHSB_MagicBarrier@CQ_HeroSoulsBriarScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D81C50, 1464 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 / operator= 0x008AB980 (inline copies in the loop), ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC, RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 /
//   0x0099EAE0; GameCalls slots 7, 72, 100 CreateEffect, 108 RemoveThing, 475 EntitySetFacingAngleTowardsThing; CScriptThing
//   slots 6 GetPos, 10 GetAngleXY, 75 IsAlive (inline through PImp), 76 IsDead (inline, IsAlive through the vtable).
// Layout: Ego_r.pdb CHSB_MagicBarrier (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18
//   (CQ_SunnyvaleMasterData: KilledBriar +0x65, as the PDB).
// Shape: ~CScriptThing and operator= are plain inline bodies (they expand in the loop re-raise; operator= reads the source Info and
//   Data into locals first); the filter holds an out-of-line-copied thing; inline_depth(0) on the two
//   "off" assignments leaves those and every exit out of line.
// Naming wave 35: identity reg 00d80f53 "HSB_MagicBarrier" in 00d80e40; Alloc 00d81b60; vtable 012d4370 slot 1; PDB ?Main@CHSB_MagicBarrier@CQ_HeroSoulsBriarScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHSB_MagicBarrier::Main (wave3/labels_alloc.tsv); PDB ?Main@CHSB_MagicBarrier@CQ_HeroSoulsBriarScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHSB_MagicBarrier@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/C3DVector.h"
#include "engine/fable_slot_types.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE       // 0x004AB130
#include "engine/CScriptThing.h"                       // : CBaseClass, vtable 0x01238C8C, 79 slots, 0xc
inline CScriptThing::~CScriptThing() { }                                 // out-of-line copy 0x004AA840
inline bool CScriptThing::IsDead() const { return !IsAlive(); }          // slot 76 (+0x130)
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }   // out-of-line copy 0x008AB980
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CScriptGameResourceObjectBase : public CBaseIntelligentPointer { public:   // vtable 0x0126008C
    CScriptGameResourceObjectBase() { }
    FABLE_FORCEINLINE ~CScriptGameResourceObjectBase() { }
};
enum ETextGroupSelectionMethod { TEXT_GROUP_SELECTION_RANDOM };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
#define FABLE_RETAIL_NSCRIPT
#include "engine/CPredicateBase.h"
#undef FABLE_RETAIL_NSCRIPT
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                  // vtable 0x012C32F0
    CScriptThing m_thing;                               // +0x04 (copied and destroyed out of line)
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive();
};
}
using NScript::CIsThingAlive;
// The filter's destructor is inlined into Main, but the CScriptThing member it destroys stays an out-of-line call (0x004AA840).
#pragma inline_depth(0)
inline CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
struct CQ_SunnyvaleMasterData {
    char pad00[0x65];
    bool KilledBriar;                                   // +0x65
};
class CEntityScriptBase { public:
    virtual void e00();
    CGameScriptInterface* Game;                         // +0x04
    CScriptThing          Me;                           // +0x08
    bool IsActiveThreadTerminating() const;             // 0x00F35B30
public:
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};
namespace NScript {
class CQ_HeroSoulsBriarScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CHSB_MagicBarrier;
};
}
using NScript::CQ_HeroSoulsBriarScript;
namespace NScript {
class CQ_HeroSoulsBriarScript::CHSB_MagicBarrier : public CEntityScriptBase {
public:
    void* ParentClass;                                  // +0x14 CQ_HeroSoulsBriarScript*
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                          // PDB ?Main@CHSB_MagicBarrier@CQ_HeroSoulsBriarScript@NScript@@EAEXXZ
};
}

void NScript::CQ_HeroSoulsBriarScript::CHSB_MagicBarrier::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptThing effect1 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    CScriptThing effect2 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    CScriptThing middle = Game->GetThingWithScriptName("HS_MiddleOfShrine");
    if (effect1.IsAlive() && effect2.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetFacingAngleTowardsThing(effect1, middle, true);
        Game->EntitySetFacingAngleTowardsThing(effect2, middle, true);
    }
    while (!PMasterData->KilledBriar) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (effect1.IsDead() && effect2.IsDead()) {
            if (IsActiveThreadTerminating())
                return;
            effect1 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false);
            effect2 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false);
            Game->EntitySetFacingAngleTowardsThing(effect1, middle, true);
            Game->EntitySetFacingAngleTowardsThing(effect2, middle, true);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(effect1, false, true);
    Game->RemoveThing(effect2, false, true);
#pragma inline_depth(0)
    effect1 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_01_OFF", Me.GetPos(), "", 0.0f, false, false);
    effect2 = Game->CreateEffect("BRIAR_ROSE_FORCEFIELD_IDLE_02_OFF", Me.GetPos(), "", 0.0f, false, false);
#pragma inline_depth()
    Game->EntitySetFacingAngleTowardsThing(effect1, middle, true);
    Game->EntitySetFacingAngleTowardsThing(effect2, middle, true);
    Game->RemoveThing(Me, false, true);
}