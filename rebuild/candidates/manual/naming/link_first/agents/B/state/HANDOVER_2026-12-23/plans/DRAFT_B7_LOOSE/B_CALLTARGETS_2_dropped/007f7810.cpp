// CTCActivationReceptorBase::AddTrigger(CTCActivationTrigger& trigger) -- appends the trigger's parent thing to Triggers.
// Leaf: ?AddTrigger@CTCActivationReceptorBase@@QAEXAAVCTCActivationTrigger@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F7810, length 58 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Triggers +0x10 is vector<CThing*> (Ego_r); [trigger+4] is CTCBase::ParentThing; caller CTCActivationTrigger::
//   OnInitialActivate 0x0077B1C0. Neighbour of RemoveTrigger 0x007F7750, as in both PDBs.
// Callees: vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Shape: the pointer is an rvalue, re-stored into the argument slot; the shared STLport push_back.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32
#define FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#include "engine/CTCActivationReceptorBase.h"
#include "engine/CTCActivationTrigger.h"

void CTCActivationReceptorBase::AddTrigger(CTCActivationTrigger& trigger)
{
    Triggers.push_back(&trigger.GetParentThing());
}
