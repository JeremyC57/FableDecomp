// NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::Main() -- tutorial barrel entity script: until the parent's game-info flag is set, wait for the hero within 2m, show the Xbox or PC game-info text, wait for it to be clicked past and set the flag; then idle until the thread terminates
// Leaf: ?Main@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012D94F0 slot 1 is stored by the factory 0x00DB7D00 registered as "NOVI_Barrel"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DB7E10, 0x1DC bytes (padded to 480), `ret`.
// Callees: CScriptThing(const CScriptThing&) 0x004ABE90 / ~CScriptThing 0x004AA840 (predicate vtable 0x012C2FE8),
//   CEntityScriptBase::SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder
//   0x00CBE2FF (__fastcall), CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0. Entity interface (+4) slots 6 IsXbox,
//   7 NewScriptFrame, 40 MsgIsGameInfoClickedPast, 70 GetHero, 115 DisplayGameInfo (cgsi_slots_aligned.tsv).
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 whose game-info-shown bool is at +0x82.
// Naming wave 35: identity reg 00dac045 "NOVI_Barrel" in 00dabac0; Alloc 00db7d00; vtable 012d94f0 slot 1; PDB ?Main@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CNOVI_Barrel::Main (wave3/labels_alloc.tsv); PDB ?Main@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
namespace NScript { class CPredicateBase; }
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CCharString { public:
    void* Data;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
// Plan 3 kit o06 (kit n09's held port, on 0x00EF7AB0 in the pick-any form, kit o05): vtable 0x012C2FE8's predicate is NScript::CIsThingConscious
//   (Ego_r + FableWin; slot owners 0x00CDDAB0 / 0x00CDDAE0, ??_G 0x00CDDB10, destructor 0x00EF7AB0), modelled by engine/CIsThingConscious.h; was a local CIsThingPredicate over a one-slot NScript::CPredicateBase stand-in.
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
namespace NScript {
class CQ_NewOakValeIntroScript {
public:
    unsigned char _pad[0x82];
    bool          GameInfoShown;                   // +0x82
public:
    class CNOVI_Barrel;                        // the entity class below (naming wave 11)
};
}
using NScript::CQ_NewOakValeIntroScript;
// CEntityScriptBase: the retail model from engine/CEntityScriptBase.h (vtable 0x012C3224, 7 slots, 0x14: Game +0x04, Me +0x08).
#include "engine/CEntityScriptBase.h"

namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_Barrel : public CEntityScriptBase {
public:
        CQ_NewOakValeIntroScript*          ParentClass;             // +0x14
private:
    virtual void Main();   // PDB ?Main@<entity>@..@@EAEXXZ: every entity override is private (slot 1)
public:
};
}
void NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::Main()
{
    {
        NScript::CIsThingConscious predicate(Me);
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass->GameInfoShown) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 2.0f)) {
            if (IsActiveThreadTerminating())
                return;
            if (Game->IsXbox()) {
                if (IsActiveThreadTerminating())
                    return;
                {
                    CCharString text("TEXT_QST_048_INSTRUCTION_BREAK_BARRELS");
                    Game->DisplayGameInfo(text);
                }
                while (!Game->MsgIsGameInfoClickedPast()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
            } else {
                if (IsActiveThreadTerminating())
                    return;
                {
                    CCharString text("TEXT_QST_048_INSTRUCTION_BREAK_BARRELS_PC");
                    Game->DisplayGameInfo(text);
                }
                while (!Game->MsgIsGameInfoClickedPast()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
            }
            if (IsActiveThreadTerminating())
                return;
            ParentClass->GameInfoShown = true;
        }
    }
    while (!IsActiveThreadTerminating())
        Game->NewScriptFrame();
}