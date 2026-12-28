#ifndef FABLE_ENGINE_CPERSONALSCRIPT_ALEXTESTSCRIPT_H
#define FABLE_ENGINE_CPERSONALSCRIPT_ALEXTESTSCRIPT_H
// Original Ego_r TPI101c2/101f2; original private SpeakCounter1c, three nested classes.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CalextestData;
class CPersonalScript_alextestScript : public CLevelScriptBase<CalextestData> {
public:
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    class CStopDrawing : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_alextestScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CalextestData* GetMasterData();
    protected:
        CPersonalScript_alextestScript& ParentClass;
        CalextestData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CSignpost : public CEntityScriptBase {
    public:
#if defined(FABLE_RETAIL_SIGNPOST_MAIN_PASS33) || defined(FABLE_RETAIL_SIGNPOST_ALLOC_PASS33) || defined(FABLE_TEST_SIGNPOST_CTOR)
        // Inferred: FableWin module 23 marks Alloc, the constructor and Main
        // inline. Main starts at section 2 offset 02353aa0.
        CSignpost(CPersonalScript_alextestScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CalextestData*>(data);
        }
#endif
#if defined(FABLE_RETAIL_SIGNPOST_MAIN_PASS33) || defined(FABLE_RETAIL_SIGNPOST_ALLOC_PASS33)
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CPersonalScript_alextestScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CSignpost(parent, data, me));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_alextestScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CalextestData* GetMasterData();
    protected:
        CPersonalScript_alextestScript& ParentClass;
        CalextestData* PMasterData;
    private:
        virtual void Init();
#ifdef FABLE_RETAIL_SIGNPOST_MAIN_PASS33
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object
            // the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in a small file it does not.
            {
                CIsThingAlive alive(Me);
                SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!IsActiveThreadTerminating()) {
                if (Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.DisplayGameInfo("TEXT_QST_055_DIARY_LOCKED");
                    while (!Game.MsgIsGameInfoClickedPast()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                Game.NewScriptFrame();
            }
        }
#else
        virtual void Main();
#endif
    };
    class CBurningPerson : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_alextestScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CalextestData* GetMasterData();
    protected:
        CPersonalScript_alextestScript& ParentClass;
        CalextestData* PMasterData;
    private:
        long SpeakCounter;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void OnPredicateFail();
        virtual void Main();
    };
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_ALEXTESTSCRIPT_ALLOC
    // Retail opt-in (NF436, row 0x00EEE6D0 Alloc): FableWin.pdb ??_7CPersonalScript_alextestScript@NScript@@6B@ / LF_CLASS (all public: the user ctor, static
    //   Alloc, the virtual overrides) for what this header does not declare yet: CPersonalScript_alextestScript, Alloc. Declarations only, no layout
    //   change; existing includers do not define the macro.
public:
    CPersonalScript_alextestScript(CScriptDataBase* data, CGameScriptInterfaceBase& game); // FableWin.pdb ??0CPersonalScript_alextestScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EEE6D0
#endif
};
}
FABLE_STATIC_ASSERT_AT(56, sizeof(NScript::CPersonalScript_alextestScript)==0x48);
FABLE_STATIC_ASSERT_AT(57, sizeof(NScript::CPersonalScript_alextestScript::CBurningPerson)==0x20);
#endif
