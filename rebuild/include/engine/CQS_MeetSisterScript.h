#ifndef FABLE_ENGINE_CQS_MEETSISTERSCRIPT_H
#define FABLE_ENGINE_CQS_MEETSISTERSCRIPT_H
// NScript::CQS_MeetSisterScript (NF434, new header; no includer before NF434). The quest-script default shape: CLevelScriptBase<NScript::CQ_SunnyvaleMasterData> with no
// members of its own.
// Layout: Ego_r.pdb CQS_MeetSisterScript (struct_layouts_egor.tsv, 92 bytes) at retail size = PDB - 0x14 = 0x48 (retail CScriptBase is
// 0x40); the landed Alloc 0x00E29990 news 0x48.
// Methods (FableWin.pdb LF_CLASS field list; the ctor is user-declared and Ego_r.pdb has no out-of-line copy, so it is inline; the
// destructor is compiler-generated): ctor (CScriptDataBase*, CGameScriptInterfaceBase&), static Alloc, and the public virtual overrides
// below, in the FableWin.pdb ??_7CQS_MeetSisterScript@NScript@@6B@ slot order (retail vftable 0x012E2194).
// Includers define FABLE_RETAIL_CLEVELSCRIPTBASE as well: the implicit destructor then calls ~CScriptBase 0x00CBD510 directly, as retail.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
#ifdef FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER
#include "engine/CEntityScriptBase.h"
#endif
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQS_MeetSisterScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQS_MeetSisterScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game); // 0x00E29990
    virtual void RegisterMain();                            // slot 1  0x00E28D40
    virtual void Main();                                    // slot 2  0x00E28DE0
    virtual void Init();                                    // slot 3  0x00E28D30
#ifdef FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER
    // The entity script "MeetSisterMessenger" (Ego_r.pdb: 28 bytes, ParentClass +0x14, PMasterData +0x18; class table 0x012E2230). Both PDBs:
    // ?Alloc / ?GetParentScript / ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@, Main private.
    class CMeetSisterMessenger : public CEntityScriptBase {
    public:
        CMeetSisterMessenger(CQS_MeetSisterScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQS_MeetSisterScript&, CScriptDataBase*, const CScriptThing&); // 0x00E28F70
        virtual CScriptBase* GetParentScript() const;       // slot 3  0x00E29010
    protected:
        CQS_MeetSisterScript& ParentClass;                  // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                // +0x18
    private:
        virtual void Main();                                // slot 1  0x00E292C0
    };
#endif
};
}
FABLE_STATIC_ASSERT_AT(27, sizeof(NScript::CQS_MeetSisterScript) == 0x48);

#ifdef FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER
FABLE_STATIC_ASSERT(sizeof(NScript::CQS_MeetSisterScript::CMeetSisterMessenger) == 0x1C);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQS_MEETSISTERSCRIPT_H
