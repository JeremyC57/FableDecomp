// NScript::CQ_MinionClifftopChaseScript::CMinionTrollSummoner::Main() -- the minion troll summoner: alive filter on Me, take scripted control (priority 4); the first
// Leaf: ?Main@CMinionTrollSummoner@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
//   time (parent flag clear) play the "CS_MINIONCHASE_TROLL" cut-scene with Me cast as MINION; set the flag, then run to
//   "M_SummonerRunOffPoint" until within 2 units, face the hero, wait until Me is hit or the hero comes within 10 units,
//   release scripted control and idle until the thread terminates
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DAA700, 1133 bytes, plain `ret`, no EH frame.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, CBaseClass dtor 0x0099A2E0, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle
//   IsValid 0x00CD23B9 / Release 0x00CD2770 / GetScriptThing 0x007E7490 / MoveToPosition 0x007E72F0 /
//   IsPerformingScriptTask 0x007E7450 / out-of-line dtor 0x007E74D0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 /
//   operator[] 0x00CD3D2E, handle operator= 0x008ABD10, movie ctor 0x006E7B60 / dtor 0x006E7B80, RunCutsceneMacro 0x00CBFB7D,
//   IsDistanceFromThingToPositionOver 0x00CBE45C, IsDistanceBetweenThingsUnder 0x00CBE2FF (all three __fastcall), CCharString
//   0x0099EBF0 / 0x0099EAE0, operator delete 0x00BFE9BC; GameCalls slots 7, 8 StartScriptingEntity, 70 GetHero,
//   72 GetThingWithScriptName, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities, 475 EntitySetFacingAngleTowardsThing;
//   CScriptThing slots 6 GetPos (impl slot 6), 21 MsgIsHitBy.
// Data: "MINION" 0x012D7A08, "CS_MINIONCHASE_TROLL" 0x012D7A10, "M_SummonerRunOffPoint" 0x012D7704, "" 0x0122D70E,
//   zero vector 0x0143E8E0.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (cut-scene-shown flag +0x54, descriptive).
// Shape: the landed CDF_ShineLight::Main 0x00E6EA30 handle model (implicit handle dtor expanded only at one return,
//   `inline_depth(0)` at the others) plus the CMagicBarrier::Main 0x00DA4E30 predicate holder. The run-off section sits in
//   its own block: that is what lets VC7.1 overlay the cut-scene's cast/movie slots with the position and the temporary
//   (0x44-byte frame; without the block the movie gets a slot of its own, 0x50).
// Naming wave 35: identity reg 00da3962 "MinionTrollSummoner" in 00da34b0; Alloc 00da5da0; vtable 012d759c slot 1; PDB ?Main@CMinionTrollSummoner@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMinionTrollSummoner::Main (wave3/labels_alloc.tsv); PDB ?Main@CMinionTrollSummoner@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMinionTrollSummoner@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#include "fable_compiler.h"
#define VPAD1(a) virtual void a() const;
#define VPAD2(a) VPAD1(a##0) VPAD1(a##1)
#define VPAD4(a) VPAD2(a##0) VPAD2(a##1)
#define VPAD8(a) VPAD4(a##0) VPAD4(a##1)
#define VPAD16(a) VPAD8(a##0) VPAD8(a##1)
#define VPAD32(a) VPAD16(a##0) VPAD16(a##1)
#define VPAD64(a) VPAD32(a##0) VPAD32(a##1)
#define VPAD128(a) VPAD64(a##0) VPAD64(a##1)
#define VPAD256(a) VPAD128(a##0) VPAD128(a##1)
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC
#include "engine/CCountedPointer.h"
struct CScriptThingImp {
    VPAD4(i0) VPAD2(i1)                                 // slots 0..5
    virtual const C3DVector& GetPos() const;            // slot 6 (+0x18)
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                           // vtable 0x01238C8C, 12 bytes
protected:
    static C3DVector NullCoord;                        // 0x0143E8E0 ?NullCoord@CScriptThing@@1VC3DVector@@A (Ego_r.pdb; engine/CScriptThing.h)
public:
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 5
#include "engine/CScriptThingSlots.h"
    // NF326 one-definition respell: the body in the shape of the self row 0x004AA980 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
    virtual const C3DVector& GetPos() const { CScriptThingImp* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }   // slot 6
#define FABLE_SLOT_FIRST 7
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
                                                  // slots 1..5
                                        // slots 7..20
    CCountedPointer<CScriptThingImp> PImp;              // +0x04
    CScriptThing(const CScriptThing& other);            // 0x004ABE90
    ~CScriptThing() { }                                 // out of line 0x004AA840
};
#define FABLE_RETAIL_NSCRIPT
#include "engine/CPredicateBase.h"
#undef FABLE_RETAIL_NSCRIPT
namespace NScript {

class CIsThingAlive : public CPredicateBase { public:                // vtable 0x012C32F0
    CScriptThing Thing;                                // +0x04 (copied inline, destroyed out of line)
    FABLE_FORCEINLINE CIsThingAlive(const CScriptThing& t) : Thing(t) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const; 
    virtual ~CIsThingAlive();
};
// The filter's dtor is inlined into Main, but its CScriptThing member's dtor stays a call (0x004AA840).
#pragma inline_depth(0)
inline CIsThingAlive::~CIsThingAlive() { }
#pragma inline_depth()
}
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
// Cast map: the shared STLport 4.6 map (stlport/fable_map.h, retail branch), Ego_r.pdb spelling map<CCharString, CScriptGameResourceObjectScriptedThingBase>:
//   no-argument ctor 0x00CDBF70, ~map 0x00CDBFB0 and operator[] 0x00CD3D2E (the last two declared only, as 0x00D29880).
#define FABLE_RETAIL_STLP_MAP
// The tree destructor, clear 0x00CD3699 and _M_erase 0x00CD344A are other rows' COMDATs: declaration only here (NF178b).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_map.h"
void __fastcall RunCutsceneMacro(const CCharString& name, std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>& cast, std::map<CCharString, bool>* flags,
                                 std::map<CCharString, CCharString>* args, bool a5, bool a6);   // 0x00CBFB7D
bool __fastcall IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
struct CMinionQuestScript {
    unsigned char _pad[0x54];
    bool          ShownTrollCutscene;                   // +0x54 (descriptive)
};
class CEntityScriptBase
{
    virtual ~CEntityScriptBase();   // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};

namespace NScript {
class CQ_MinionClifftopChaseScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CMinionTrollSummoner;
};
}
using NScript::CQ_MinionClifftopChaseScript;
namespace NScript {
class CQ_MinionClifftopChaseScript::CMinionTrollSummoner : public CEntityScriptBase {
public:
        CGameScriptInterface* Game;                         // +0x04
    CScriptThing          Me;                           // +0x08
    CMinionQuestScript*   ParentClass;                  // +0x14
    void*                 PMasterData;                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CMinionTrollSummoner@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
};
}

void NScript::CQ_MinionClifftopChaseScript::CMinionTrollSummoner::Main()
{
    SetPredicate(NScript::CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
    CScriptGameResourceObjectScriptedThingBase summoner;
    if (summoner.IsValid())
        summoner.Release();
    while (!Game->StartScriptingEntity(Me, summoner, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
    }
    if (IsActiveThreadTerminating())
#pragma inline_depth(0)
        return;
#pragma inline_depth()
    if (!ParentClass->ShownTrollCutscene) {
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["MINION"] = summoner;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CGameScriptInterface* game = Game;
        game->PauseAllNonScriptedEntities(true);
        RunCutsceneMacro("CS_MINIONCHASE_TROLL", cast, 0, 0, false, true);
        game->PauseAllNonScriptedEntities(false);
    }
    ParentClass->ShownTrollCutscene = true;
    {
    CScriptThing runOffPoint = Game->GetThingWithScriptName("M_SummonerRunOffPoint");
    C3DVector runOffPos = runOffPoint.GetPos();
    while (IsDistanceFromThingToPositionOver(summoner.GetScriptThing(), runOffPos, 2.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
        summoner.MoveToPosition(runOffPos, 0.0f, (EScriptEntityMoveType)1, false, true);
        while (summoner.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
    }
    if (IsActiveThreadTerminating())
#pragma inline_depth(0)
        return;
#pragma inline_depth()
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
    while (!Me.MsgIsHitBy("") && !IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
    }
    if (IsActiveThreadTerminating())
#pragma inline_depth(0)
        return;
#pragma inline_depth()
    summoner.Release();
    for (;;) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
            return;
#pragma inline_depth()
    }
    }
}