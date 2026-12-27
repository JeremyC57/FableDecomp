// public: virtual __thiscall CCreatureAction_SitDown::~CCreatureAction_SitDown(void)
// Leaf: ??1CCreatureAction_SitDown@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABAA0, oracle length 75 bytes.
// Name: FableWin.pdb (one PDB name set). The destructor is the implicit one: retail stores no class table in it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR
#include "engine/CCreatureAction_SitDown.h"

namespace {
void EmitCCreatureAction_SitDownDestructor(CCreatureAction_SitDown* action)   // emits the implicit destructor; not a retail function
{
    action->CCreatureAction_SitDown::~CCreatureAction_SitDown();
}
}
