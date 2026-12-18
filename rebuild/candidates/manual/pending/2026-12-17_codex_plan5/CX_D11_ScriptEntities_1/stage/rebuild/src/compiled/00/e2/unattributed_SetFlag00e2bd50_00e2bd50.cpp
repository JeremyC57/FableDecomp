// Leaf: ?OnPredicateFail@CAS_Trickster@CV_AmbushScamScript@NScript@@EAEXXZ
// Retail 0x00E2BD50 in CV_AmbushScamScript
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENTITYSCRIPTBINDING_FORCEINLINE_CTOR
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CV_AmbushScamScript.h"

namespace NScript {

void CV_AmbushScamScript::CAS_Trickster::OnPredicateFail()
{
    ParentClass.TricksterDeadOrLeft = true;
}

} // namespace NScript
