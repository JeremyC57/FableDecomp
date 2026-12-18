#ifndef FABLE_ENGINE_CQ_GUILDTRAININGWOODSWILLSCRIPT_H
#define FABLE_ENGINE_CQ_GUILDTRAININGWOODSWILLSCRIPT_H
// NScript::CQ_GuildTrainingWoodsWillScript (NF436, new header; no includer before NF436). Base CLevelScriptBase<NScript::CQ_SunnyvaleMasterData> (FableWin.pdb LF_BCLASS) with the
// class's own members.
// Layout: Ego_r.pdb CQ_GuildTrainingWoodsWillScript (struct_layouts_egor.tsv, 100 bytes) at retail offsets = PDB - 0x14 (retail CScriptBase is 0x40; no STLport
// container in the class); retail size 0x50 (the landed Alloc 0x00D68EA0 news 0x50). Member names / types: Ego_r.pdb and FableWin.pdb.
// Methods (FableWin.pdb LF_CLASS field list, all public; Ego_r.pdb has no out-of-line ctor copy, so it is inline; the destructor is
// compiler-generated): ctor (CScriptDataBase*, CGameScriptInterfaceBase&), static Alloc, and the virtual overrides below
// (FableWin.pdb ??_7CQ_GuildTrainingWoodsWillScript@NScript@@6B@ slot order; retail vftable 0x012D1E08). The class's other methods are not declared yet.
// Includers define FABLE_RETAIL_CLEVELSCRIPTBASE as well: the implicit destructor then calls ~CScriptBase 0x00CBD510 directly, as retail.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
#ifdef FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
#include "engine/CEntityScriptBase.h"
#endif
class CScriptDataBase;
class CGameScriptInterfaceBase;
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_GuildTrainingWoodsWillScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_GuildTrainingWoodsWillScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game); // 0x00D68EA0
    virtual void RegisterMain();                            // slot 1  0x00D677D0
    virtual void Main();                                    // slot 2  0x00D67890
#ifdef FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
    // FableWin register_scripts.obj 03774DC0, 03774E00 and 03775090.
    void InitialiseVariables() {
        MissionSucceeded = false;
        MissionFailed = false;
        MissionOver = false;
        WhisperAnimate = false;
        BanditsAlive = true;
    }
    void WatchForTermination();                                          // 00D68600
    void DoMission();                                                    // 00D68AE0
#ifdef FABLE_RETAIL_GUILD_WOODS_WILL_DOMISSION_PASS34
    // Opt-in (MC2, row 0x00D68AE0 DoMission): the two members DoMission spawns / calls. Ego_r.pdb + FableWin.pdb
    // ?WatchForLeaving@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ (FableWin 0x03775340) and ?EndMission@..@@QAEXXZ
    // (Ego_r 0x00D82D00, FableWin 0x03775450). Declarations only; no layout change.
    void WatchForLeaving();                                              // 0x00D68C50
    void EndMission();                                                   // 0x00D68CD0
#endif
    class CWillWhisper : public CEntityScriptBase {
    public:
        typedef CQ_GuildTrainingWoodsWillScript TParentClass;
        CWillWhisper(CQ_GuildTrainingWoodsWillScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingWoodsWillScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_GuildTrainingWoodsWillScript& ParentClass;                     // +0x14, FableWin type E9B6
        CQ_SunnyvaleMasterData* PMasterData;                              // +0x18, FableWin type 10092
    private:
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
#endif
    bool MissionSucceeded;                        // +0x48 (Ego_r.pdb +0x5c; FableWin.pdb bool)
    bool MissionFailed;                           // +0x49 (Ego_r.pdb +0x5d; FableWin.pdb bool)
    bool MissionOver;                             // +0x4a (Ego_r.pdb +0x5e; FableWin.pdb bool)
    bool WhisperAnimate;                          // +0x4b (Ego_r.pdb +0x5f; FableWin.pdb bool)
    bool BanditsAlive;                            // +0x4c (Ego_r.pdb +0x60; FableWin.pdb bool)
};
}
FABLE_STATIC_ASSERT_AT(32, sizeof(NScript::CQ_GuildTrainingWoodsWillScript) == 0x50);
#ifdef FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
FABLE_STATIC_ASSERT_AT(64, sizeof(NScript::CQ_GuildTrainingWoodsWillScript::CWillWhisper) == 0x1c);
#endif

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_GUILDTRAININGWOODSWILLSCRIPT_H
