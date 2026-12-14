// Leaf: ?GetTrickster@CV_AmbushScamScript@NScript@@QAE?AVCScriptThing@@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: the TRet helpers expand at the return sites. A zero-depth
// scope keeps their CScriptThing copy and destruction calls visible.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
// Inline-budget: expand the literal comparisons directly. The ordinary
// text operator has a different out-of-line tail call at 00419EE0.
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CV_AmbushScamScript.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRet.h"
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline CCharString CScriptThing::GetDataString() const { if (PImp.IsNull()) return NullString; return PImp->GetDataString(); }

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> inline TRet<CScriptThing>::TRet(const CScriptThing& other) : Val(other) {}

template<> inline CScriptThing TRet<CScriptThing>::Return() { return Val; }

template<> inline TRet<CScriptThing>::~TRet() {}

#ifdef _MSC_VER
#pragma inline_depth()
#endif
CScriptThing NScript::CV_AmbushScamScript::GetTrickster()
{
    CScriptThing Bob;
    TRet<CScriptThing> _Fail_Val(Bob);
    std::vector<CScriptThing> Tricksters;
    CScriptThing trickster;
    CCharString data;
    long num = Game.GetAllThingsWithScriptName("AS_Trickster", Tricksters);
    if (false) {} else for (long idx = 0; idx < num; ++idx) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        trickster = Tricksters[idx];
        if (trickster.IsAlive()) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (MoralitySwitch && ScriptTextEquals(trickster.GetDataString(), "Good")) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                return trickster;
            }
            if (!MoralitySwitch && ScriptTextEquals(trickster.GetDataString(), "Evil")) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                return trickster;
            }
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    return Bob;
}
