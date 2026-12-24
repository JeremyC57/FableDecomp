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
//   CSpawnedFunc0<CTestTheInventoryScript> vtable 0x012F59AC.
// Layout: retail CScriptBase 0x40 bytes, GSI +0x40, the cleared bool at +0x48 (descriptive name) -- the model of the
//   landed sibling CTestTheInventoryScript::TestForLampOff 0x00EEED20.
// Shape: `while (!GSI->MsgIsLevelLoaded("Empty"))` (implicit conversion temporary, neg/sbb/inc negation) with the
//   termination test inside; the spawned thread is the TestForLampOff new-expression (its name a conditional temporary
//   guarded by bit 0 of ebx, whose flag word is zeroed at entry).
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eeee40 at 00cda94a with name "TestTheInventory"; Alloc news + stores script vtable 012f5998; PDB ?Alloc@CTestTheInventoryScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CTestTheInventoryScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CTestTheInventoryScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTestTheInventoryScript@@UAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);
    ~CCharString();                                     // 0x0099EAE0
};


// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"                     // CCountedPointer<T> for CSpawnedFuncBase::PPredicate (header contract)
#include "engine/CSpawnedFuncBase.h"

template <class T> struct CSpawnedFunc0 : CSpawnedFuncBase {
    void (T::*Func)();                                  // +0x34
    T* PClass;                                          // +0x38
    CSpawnedFunc0(const CCharString& name, unsigned long id, T* pclass, void (T::*func)())
        : CSpawnedFuncBase(name, id), Func(func), PClass(pclass) {}
    virtual void SuspendableProcess() { (PClass->*Func)(); }
};

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CTestTheInventoryScript : public CScriptBase {
public:
    CGameScriptInterface* GSI;                          // +0x40
    unsigned char         _pad44[4];
    bool                  TestFlag;                     // +0x48 (descriptive)
    void TestForLampOn();                               // 0x00EEEC00
public:
    virtual void Main();                          // PDB ?Main@CTestTheInventoryScript@NScript@@UAEXXZ
};
}
using NScript::CTestTheInventoryScript;

void NScript::CTestTheInventoryScript::Main()
{
    TestFlag = false;
    while (!GSI->MsgIsLevelLoaded("Empty")) {
        GSI->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    AddSpawnedFunction(new CSpawnedFunc0<CTestTheInventoryScript>("TestForLampOn", 0, this,
                                                                 &CTestTheInventoryScript::TestForLampOn),
                       CCharString("", -1));
    GSI->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    GSI->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    GSI->ActivateQuest("QuestNotInScripts");
}