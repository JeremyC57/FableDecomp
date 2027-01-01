"""w12/d6.py : CFadeinSummoner of CQ_MinionCampScript"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from dlib import *
SW='FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER'
hdr('engine/CQ_MinionCampScript.h',('#endif // FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION\n','''#endif // FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
#ifdef %s
// Opt-in (rows 0x00D9F6C0, 0x00D9FD80, 0x00D9FE40): the nested entity script CFadeinSummoner, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CFadeinSummoner@CQ_MinionCampScript@NScript@@; Ego_r.pdb layout, sizeof 0x28: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18, MyAlpha +0x1c, AlphaGradient +0x20, AlphaMax +0x24). Main / Init are private virtual (EAE), PhaseMe / GetAlphaChange private (AAE),
// GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_MinionCampScript::CFadeinSummoner : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D9F5B0
    virtual CScriptBase* GetParentScript() const;                        // 0x00D9F650
protected:
    CQ_MinionCampScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    float MyAlpha;
    float AlphaGradient;
    bool AlphaMax;
    virtual void Main();                                                 // 0x00D9F6C0
    virtual void Init();                                                 // 0x00D9F660
    void PhaseMe();                                                      // 0x00D9FD80
    float GetAlphaChange();                                              // 0x00D9FE40
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_MinionCampScript::CFadeinSummoner) == 0x28);
#endif // %s
'''%(SW,SW)))
B='''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define %s
'''%SW
out('00d9fd80','''// NScript::CQ_MinionCampScript::CFadeinSummoner::PhaseMe() -- raises the alpha of the summoner to 0.85 and lowers it to 0 again, one step per frame, unless the script terminates
// Leaf: ?PhaseMe@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9FD80, 180 bytes. Caller: CFadeinSummoner::Main 0x00D9F6C0.
// Name: Ego_r.pdb and FableWin.pdb, private.
// Callees: CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30, GetAlphaChange 0x00D9FE40, slot 510 of the interface (EntitySetAlpha).
'''+B+'''#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_MinionCampScript::CFadeinSummoner::PhaseMe()
{
    if (!AlphaMax) {
        if (!IsActiveThreadTerminating()) {
            MyAlpha += GetAlphaChange();
            Game->EntitySetAlpha(Me, MyAlpha, true);
            if (MyAlpha >= 0.85f) {
                AlphaMax = true;
                MyAlpha -= MyAlpha - 0.85f;
            }
        }
    } else {
        if (!IsActiveThreadTerminating()) {
            MyAlpha -= GetAlphaChange();
            Game->EntitySetAlpha(Me, MyAlpha, true);
            if (MyAlpha <= 0.0f) {
                AlphaMax = false;
                MyAlpha = -MyAlpha;
            }
        }
    }
}
''')
out('00d9fe40','''// NScript::CQ_MinionCampScript::CFadeinSummoner::GetAlphaChange() -- the alpha step of one frame: the time left of the chant times AlphaGradient plus 0.12, a flat 0.02 after the chant, 0 when the script terminates
// Leaf: ?GetAlphaChange@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9FE40, 112 bytes. Caller: CFadeinSummoner::PhaseMe 0x00D9FD80.
// Name: Ego_r.pdb and FableWin.pdb, private.
// Callees: slot 90 of the interface 0x0143E8F8 (GetTimer, twice), CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30. Constants: 0.0f 0x0122DEDC, 0.02f 0x012C26F8, 0.12f 0x012C26FC.
// Shape: with if / else in both arms the shared `return 0.0f` stays in the arm of the finished timer; an early return without else moves it.
'''+B+'''#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

float NScript::CQ_MinionCampScript::CFadeinSummoner::GetAlphaChange()
{
    if (ParentClass.ChantTimer.GetTime() <= 0) {
        if (IsActiveThreadTerminating())
            return 0.0f;
        else
            return 0.02f;
    } else {
        if (IsActiveThreadTerminating())
            return 0.0f;
        else
            return AlphaGradient * ParentClass.ChantTimer.GetTime() + 0.12f;
    }
}
''')
t=get('00d9f6c0')
def cut(t,a,b):
    i=t.index(a); j=t.index(b,i); return t[:i]+t[j:]
t=t.replace('#include "fable_compiler.h"\nnamespace NScript { class CPredicateBase; }\n','#include "fable_compiler.h"\n'+B+'namespace NScript { class CPredicateBase; }\n#include "fable_string.h"\n')
t=cut(t,'class CCharString { public:','void operator delete(void* p);')
t=t.replace('#define FABLE_RETAIL_NSCRIPT\n#include "engine/CScriptThing.h"','#include "engine/CScriptThing.h"').replace('#define FABLE_RETAIL_BASE_OBJECT\n#include "engine/CBaseObject.h"','#include "engine/CBaseObject.h"')
t=cut(t,'namespace NScript {\nclass CQ_MinionCampScript {','void NScript::CQ_MinionCampScript::CFadeinSummoner::Main()').replace('#pragma auto_inline(on)\nextern "C" int','#pragma auto_inline(on)\n#include "engine/CQ_MinionCampScript.h"\nextern "C" int')
t=t.replace('ParentClass->CurrentStage','ParentClass.CurrentStage')
out('00d9f6c0',t)
