// NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Main() -- graveyard magic barrier: under an alive filter on Me, create the two red
// Leaf: ?Main@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
//   force-field idle effects at Me (oriented by Me's XY angle); then every frame, once both effects are dead, re-create them
// Retail: Fable.exe @ 0x00CE0600, 795 bytes (+ int3 padding), plain `ret`.
// Callees: CIsThingAlive filter (vtable 0x012C32F0, CScriptThing copy 0x004ABE90, out-of-line ~CScriptThing 0x004AA840),
//   SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0 ("" 0x0122D70E,
//   "NEW_RED_FORCEFIELD_IDLE_01" 0x012C354C, "NEW_RED_FORCEFIELD_IDLE_02" 0x012C3530), CCountedPointer::operator= 0x00704580,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; CScriptThing slots 6 GetPos, 10 GetAngleXY, 76 IsDead; GameCalls
//   slots 7 NewScriptFrame, 100 CreateEffect.
// Layout: entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, two effect CScriptThings at
//   +0x1c / +0x28. CScriptThing / CCountedPointer / CGameScriptInterface as the landed CMK_HS2_SOUL::Main 0x00CE0920.
// Shape: __forceinline ~CScriptThing; the first two creations assign the WHOLE thing (`Effect1 = ...`, implicit inline
//   operator=; `.PImp =` there lets VC cache &Effect1.PImp in ebx instead of the vptr in ebp); the loop ones assign `.PImp` (inline counted operator=
//   forwarding); the two loop re-creations put inline_depth(0) just before the `;` so their temporaries' destructors call
//   0x004AA840, while the first two expand inline.
// Naming wave 35: identity reg 00cde8cf "EndGameBarrier" in 00cde420; Alloc 00cdfe30; vtable 012c3434 slot 1; PDB ?Main@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@; refs=1; replaces CMagicBarrierGraveyard::Main: current name also held by 00da5490; CMagicBarrierGraveyard::Main is at 00da5490 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMagicBarrierGraveyard@@UAEXXZ`; this source now defines the PDB member (class CMagicBarrierGraveyard renamed CEndGameBarrier); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_VIRTUALS
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CIsThingAlive.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
template<> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline CScriptThing::CScriptThing() { }   // 0x006E7B40
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    ForceField1 = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    ForceField2 = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false);
    while (!IsActiveThreadTerminating()) {
        if (ForceField1.IsDead() && ForceField2.IsDead()) {
            if (IsActiveThreadTerminating())
                return;
            ForceField1.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_01", Me.GetPos(), "", Me.GetAngleXY(), false, false).PImp
#pragma inline_depth(0)
            ;
#pragma inline_depth()
            ForceField2.PImp = Game->CreateEffect("NEW_RED_FORCEFIELD_IDLE_02", Me.GetPos(), "", Me.GetAngleXY(), false, false).PImp
#pragma inline_depth(0)
            ;
#pragma inline_depth()
        }
        Game->NewScriptFrame();
    }
}

void* __cdecl operator new(unsigned int size);
// The constructor and Alloc 0x00CDFE30 are inline as FableWin.pdb has them; Alloc stores the class table, and with it Main is written.
inline NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::CEndGameBarrier(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}

// Fidelity: scaffolding, not retail. In retail the script's RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CPersonalScript_GlobalThingsScript::CEndGameBarrier::Alloc; }
}
