#ifndef FABLE_ENGINE_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_H
#define FABLE_ENGINE_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_H
// PDB Ego_r TPI 0x12364 and retail ctor 00cde350: CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>.
// Layout: CLevelScriptBase is 0x48 with Game +0x40 and MasterScriptData +0x44; owner has no fields.
// Native owner ctor 00cde350 and registered factory confirm this layout; donor containers are larger.
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CPersonalScript_GlobalThingsScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();
    virtual void Main();
    // Init and OnPersist are inherited from CScriptBase.
    class CArcheryCompetitionSignpost : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CARCHERYCOMPETITIONSIGNPOST_CTOR
    // Opt-in (row 0x00CDEB40): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CArcheryCompetitionSignpost@CPersonalScript_GlobalThingsScript@NScript@@.
public:
    CArcheryCompetitionSignpost(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
    // the class table 0x012C3208 has these functions too
private:
    virtual void Init();                                                 // slot 2, 0x00CDEC20
    virtual void OnPersist(CPersistContext&);                            // slot 4, 0x00CDEC30
#endif
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CBSGateGuard : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CBowerstoneTeleportPointMarker : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CClickableDoor : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool IsDoorOpen;
    };
    class CDragonGate : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33) || defined(FABLE_RETAIL_DRAGON_GATE_ALLOC_PASS33) || defined(FABLE_TEST_DRAGON_GATE_CTOR)
        // Inferred: FableWin module 23 marks Alloc, the constructor and Main
        // inline. Main starts at section 2 offset 01e58c70.
        CDragonGate(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
#endif
#if defined(FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33) || defined(FABLE_RETAIL_DRAGON_GATE_ALLOC_PASS33)
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CDragonGate(parent, data, me));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
    private:
#ifdef FABLE_RETAIL_DRAGON_GATE_MAIN_PASS33
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.SetThingAsUsable(Me, false);
        }
#else
        virtual void Main();
#endif
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CEndGameBarrier : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_EMIT_VFTABLE
        // Opt-in (row 0x00CE0EC0, the deleting destructor; C_SCRIPTNAMES_1). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so
        // that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
        struct EmitVftable;
        CEndGameBarrier(CPersonalScript_GlobalThingsScript& parent, CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me), ParentClass(parent) { }
#endif
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_ALLOC_INCLASS
        // Opt-in (agent BEH4, 2026-12-06, row 0x00CDFE30; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; with the out-of-line ctor declared. The #else line is the
        // unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CEndGameBarrier(parent, data, me)); }
        CEndGameBarrier(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);   // 0x00CDFEB0 (FableWin.pdb ??0CEndGameBarrier@CPersonalScript_GlobalThingsScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z: one PDB; the landed row's Leaf)
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        CScriptThing ForceField1;
    private:
        CScriptThing ForceField2;
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CENDGAMEBARRIER_VIRTUALS
    private:   // opt-in (C_SCRIPTNAMES_1): further overrides from the PDB name sets (EAE); declarations only, no layout change
        virtual void Init();
        virtual void OnPredicateFail();
#endif
    };
    class CFifteenKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CFiftyKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CFiveKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CHERO_GUILD_TELEPORT_MARKER : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CHundredKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CInvisibleBarrier : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CKG_Gate : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CLadyGreysBed : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool GotKey;
    };
    class CMK_HS2_SOUL : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CMK_HS3_SOUL : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CMK_HSE_SOUL : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class COF_MainGates : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_DEMON_DOORS_REGISTRATION_PASS29
        COF_MainGates(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CSeventyFiveKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTargetForKey : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool TargetForKeyDone;
    };
    class CTeleportPoint : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTenKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTestGateSwitch : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    private:
        bool GatesOpen;
    };
    class CThirtyKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTwentyFiveKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
    class CTwentyKeyChest : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_GlobalThingsScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();
    protected:
        NScript::CPersonalScript_GlobalThingsScript & ParentClass;
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;
    };
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_ALLOC
    // Retail opt-in (NF436, row 0x00CE19A0 Alloc): FableWin.pdb ??_7CPersonalScript_GlobalThingsScript@NScript@@6B@ / LF_CLASS (all public: the user ctor, static
    //   Alloc, the virtual overrides) for what this header does not declare yet: CPersonalScript_GlobalThingsScript, Alloc. Declarations only, no layout
    //   change; existing includers do not define the macro.
public:
    CPersonalScript_GlobalThingsScript(CScriptDataBase* data, CGameScriptInterfaceBase& game); // FableWin.pdb ??0CPersonalScript_GlobalThingsScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00CE19A0
#endif
};
}
FABLE_STATIC_ASSERT_AT(319, sizeof(NScript::CPersonalScript_GlobalThingsScript) == 0x48);
#endif
