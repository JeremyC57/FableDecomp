// CTCActivationTrigger::SetPTCReceptor(CTCActivationReceptorBase*) -- keeps the receptor (+0x0C)
// Leaf: ?SetPTCReceptor@CTCActivationTrigger@@QAEXPAVCTCActivationReceptorBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077B070, 10 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_SETRECEPTOR
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#include "engine/CTCActivationTrigger.h"
void CTCActivationTrigger::SetPTCReceptor(CTCActivationReceptorBase* receptor) { PTCReceptor = receptor; }
