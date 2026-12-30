#ifndef FABLE_ENGINE_CV_TRAVELLINGHEROESSCRIPT_H
#define FABLE_ENGINE_CV_TRAVELLINGHEROESSCRIPT_H
// PDB Ego_r TPI 0x1134a and retail ctor 00edeba0: CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>.
// Layout: base 0x48; seh_Rival/Girl/Boy at 0x48/0x58/0x68; six flags at 0x78..0x7d; csargs at 0x80.
// Native 00edec50 stores the six flags; 00ee40a0 allocates 0x8c. The donor has larger STL containers.
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_TravellingHeroesScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    void GossipSetup(CCharString, CCharString, CCharString, CCharString); // Ego_r TPI 0x11337; native 00ee07e0
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
    // NF68 opt-in (row 0x00EE2490 CTH_Thunder::Main): Ego_r.pdb / FableWin.pdb ?ThunderChatter@CV_TravellingHeroesScript@NScript@@QAEXXZ
    // (retail 0x00EE29D0) and ?PlayCutscene@CV_TravellingHeroesScript@NScript@@QAEXVCCharString@@@Z (retail 0x00EE2DB0). Declarations only.
    void ThunderChatter();                                               // 0x00EE29D0
    void PlayCutscene(CCharString name);                                 // 0x00EE2DB0
#endif
#ifdef FABLE_RETAIL_TRAVELLING_HEROES_CONVERSATION_PASS33
    // Ego_r and FableWin agree on the public member at 00EE2A80.
    void DoConversation(long line);
#endif
    CScriptGameResourceObjectScriptedThingBase seh_Rival;
    CScriptGameResourceObjectScriptedThingBase seh_Girl;
    CScriptGameResourceObjectScriptedThingBase seh_Boy;
    bool ThunderKidsTalking;
    bool ThunderSceneStarted;
    bool ThunderSceneDone;
    bool MazeCutsceneDone;
    bool WhisperCutscenePlayed;
    bool SnowTrollSceneDone;
    std::map<CCharString,CCharString,std::less<CCharString>,std::allocator<std::pair<CCharString const ,CCharString> > > csargs;
    class CTH_MagicBarrier : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTH_Maze : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTH_SnowTroll : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_CTOR
        // Opt-in (row 0x00EE02C0): the constructor; names in FableWin.pdb, Ego_d.pdb.
        CTH_SnowTroll(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EE02C0 ??0CTH_SnowTroll@CV_TravellingHeroesScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
#endif
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_EMIT_VFTABLE
        // Opt-in (row 0x00EE1BE0, the deleting destructor; C_SCRIPTNAMES_1). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so
        // that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
        struct EmitVftable;
        CTH_SnowTroll(CV_TravellingHeroesScript& parent, CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me), ParentClass(parent) { }
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        CScriptThing Entrance;
    private:
        CScriptThing Exit;
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_CTH_SNOWTROLL_VIRTUALS
    private:   // opt-in (C_SCRIPTNAMES_1): further overrides from the PDB name sets (EAE); declarations only, no layout change
        virtual void Init();
        virtual void OnPredicateFail();
#endif
    };
    class CTH_Thunder : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER_GETMASTERDATA
        // NF71 opt-in (round 7, row 0x00EE2490 CTH_Thunder::Main): FableWin.pdb
        // ?GetMasterData@CTH_Thunder@CV_TravellingHeroesScript@NScript@@QAEPAVCQ_SunnyvaleMasterData@3@XZ (public; Ego_r.pdb and retail
        // expand it: `mov eax,[esi+18h] ; cmp dword ptr [eax+4],384h` at 0x00EE24EE).
        NScript::CQ_SunnyvaleMasterData* GetMasterData() { return PMasterData; }
#endif
    private:
        virtual void Main();
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER_PREDICATEFAIL
        // Opt-in (row 0x00EE0030, slot 5 of table 0x012F425C): FableWin.pdb ?OnPredicateFail@CTH_Thunder@CV_TravellingHeroesScript@NScript@@EAEXXZ.
        virtual void OnPredicateFail();
#endif
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTH_ThunderBoy : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_THUNDERBOY_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EDF360
        virtual void OnPredicateFail();   // 0x00EDF370
#endif
    };
    class CTH_ThunderGirl : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_THUNDERGIRL_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EDF9C0
        virtual void OnPredicateFail();   // 0x00EDF9D0
#endif
    };
    class CTH_Trigger_Bowerstone : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        bool IsNightTime(); // private, Ego_r TPI 0x11374; native 00ee13b0
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool ThunderInPlay;
#ifdef FABLE_RETAIL_CTH_TRIGGER_BOWERSTONE_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE0C10
        virtual void OnPredicateFail();   // 0x00EE0C20
#endif
    };
    class CTH_Trigger_Guild_Maze : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool ExitThisLoop;
#ifdef FABLE_RETAIL_CTH_TRIGGER_GUILD_MAZE_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE0490
        virtual void OnPredicateFail();   // 0x00EE04A0
#endif
    };
    class CTH_Trigger_Guild_Rose : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_TRIGGER_GUILD_ROSE_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE0580
        virtual void OnPredicateFail();   // 0x00EE0590
#endif
    };
    class CTH_Trigger_NorthernWastes : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_TRIGGER_NORTHERNWASTES_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE1BA0
        virtual void OnPredicateFail();   // 0x00EE1BB0
#endif
    };
    class CTH_Trigger_Oakvale : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_TRIGGER_OAKVALE_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE09E0
        virtual void OnPredicateFail();   // 0x00EE09F0
#endif
    };
    class CTH_Trigger_Oakvale_Gossip : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_TRIGGER_OAKVALE_GOSSIP_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE0670
        virtual void OnPredicateFail();   // 0x00EE0680
#endif
    };
    class CTH_Whisper : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_WHISPER_GETMASTERDATA
        // B12A opt-in (row 0x00EE3140 CTH_Whisper::Main): FableWin.pdb ?GetMasterData@CTH_Whisper@CV_TravellingHeroesScript@NScript@@QAEPAVCQ_SunnyvaleMasterData@3@XZ,
        // called by FableWin Main at 0x03AC644A for the PostSavePosition test; inline in retail ([esi+18h]). Same form as CTH_Thunder's.
        NScript::CQ_SunnyvaleMasterData* GetMasterData() { return PMasterData; }
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TravellingHeroesScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CV_TravellingHeroesScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
#ifdef FABLE_RETAIL_CTH_WHISPER_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void Init();   // 0x00EE0200
        virtual void OnPredicateFail();   // 0x00EE0210
#endif
    };
#ifdef FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00EE40A0 NScript::CV_TravellingHeroesScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00EDEBA0 ??0CV_TravellingHeroesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public, user-declared) and the script factory
    // ?Alloc@CV_TravellingHeroesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Declaration and
    // in-class Alloc body only, no layout change.
public:
    CV_TravellingHeroesScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);     // 0x00EDEBA0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CV_TravellingHeroesScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(185, sizeof(NScript::CV_TravellingHeroesScript) == 0x8c);
#endif
