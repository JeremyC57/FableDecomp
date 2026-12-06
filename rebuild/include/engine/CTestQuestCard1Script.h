#ifndef FABLE_ENGINE_CTESTQUESTCARD1SCRIPT_H
#define FABLE_ENGINE_CTESTQUESTCARD1SCRIPT_H
// Original Ego_r TPI 0x117c1: CLevelScriptBase<NScript::CEmptyData>, one public bool.
// Layout: native constructor 00eeeea0 stores Game +0x40 and MasterScriptData +0x44;
// Main writes Accepted4SecondBoast +0x48. Alloc 00eef540 allocates 0x4c bytes.
// Native owner vtable 012f5a78 slot 2 and both PDB name sets establish Main.
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
namespace NScript {
class CEmptyData;
class CTestQuestCard1Script : public CLevelScriptBase<CEmptyData> {
public:
    CTestQuestCard1Script(CScriptDataBase*, CGameScriptInterfaceBase&);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void RegisterMain();
    bool Accepted4SecondBoast;
    virtual void Main();
#ifdef FABLE_RETAIL_CTESTQUESTCARD1SCRIPT_WAITFORBOASTS_INCLASS
    // Opt-in (agent BEH2, 2026-12-06, row 0x00EEF510; coordinator ruling: the in-class form): FableWin.pdb
    // ?WaitForBoasts@CTestQuestCard1Script@NScript@@QAEXXZ (one PDB), defined in the class as FableWin's level-script members are (in the class
    // .hpp: BEH SCRIPT_ALLOC_FORM.tsv), so a row taking its address emits it pick-any. Retail 0x00EEF510 is a lone `ret`. The #else line is the
    // unchanged default declaration. No layout change.
    void WaitForBoasts() { }
#else
    void WaitForBoasts();
#endif
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CTestQuestCard1Script) == 0x4c);
#endif
