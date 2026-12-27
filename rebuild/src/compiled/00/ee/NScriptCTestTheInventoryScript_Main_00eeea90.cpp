// NScript::CTestTheInventoryScript::Main() -- inventory test script: clear the +0x48 flag, wait (frame by frame) until the level "Empty" is loaded, spawn the TestForLampOn thread, yield two frames and activate the quest "QuestNotInScripts"
// Leaf: ?Main@CTestTheInventoryScript@NScript@@UAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EEEA90, length 368 bytes (plain `ret`).
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CScriptBase::IsActiveThreadTerminating
//   @ 0x00CB7940, the implicit global operator new @ 0x00BFEA1A, CSpawnedFuncBase::CSpawnedFuncBase(const CCharString&, unsigned long)
//   @ 0x00CDD450, CScriptBase::AddSpawnedFunction(CSpawnedFuncBase*, const CCharString&) @ 0x00CB7E50,
//   CTestTheInventoryScript::TestForLampOn @ 0x00EEEC00 (the thread's member-function pointer); CGameScriptInterface slots
//   (ghidra_out/cgsi_slots_aligned.tsv) 7 NewScriptFrame, 16 MsgIsLevelLoaded, 276 ActivateQuest.
// Strings: "Empty" @ 0x012F59EC, "TestForLampOn" @ 0x012F59DC, "" @ 0x0122D70E, "QuestNotInScripts" @ 0x012F59C8.
//   CSpawnedFunc<CTestTheInventoryScript> vtable 0x012F59AC.
// Layout: retail CScriptBase 0x40 bytes, GSI +0x40, the cleared bool at +0x48 (descriptive name) -- the model of the
//   landed sibling CTestTheInventoryScript::TestForLampOff 0x00EEED20.
// Shape: `while (!GSI->MsgIsLevelLoaded("Empty"))` (implicit conversion temporary, neg/sbb/inc negation) with the
//   termination test inside; the spawned thread is the TestForLampOff new-expression (its name a conditional temporary
//   guarded by bit 0 of ebx, whose flag word is zeroed at entry).
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eeee40 at 00cda94a with name "TestTheInventory"; Alloc news + stores script vtable 012f5998; PDB ?Alloc@CTestTheInventoryScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CTestTheInventoryScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CTestTheInventoryScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTestTheInventoryScript@@UAEXXZ`; the PDB member since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTESTTHEINVENTORYSCRIPT_LAMP_THREADS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CTestTheInventoryScript.h"
using NScript::CTestTheInventoryScript;

void NScript::CTestTheInventoryScript::Main()
{
    IgnoreNextLoad = false;
    while (!Game->MsgIsLevelLoaded("Empty")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AddSpawnedFunction(new CSpawnedFunc<CTestTheInventoryScript>("TestForLampOn", 0, this,
                                                                 &CTestTheInventoryScript::TestForLampOn),
                       CCharString("", -1));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->ActivateQuest("QuestNotInScripts");
}
