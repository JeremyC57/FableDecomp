// Non-const game-thing query for a const perception pointer.
// Leaf: ??$GetTC@$$CBVCTCPerceiveThing@@@CThing@@QAE_NPAPBVCTCPerceiveThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_OPINIONREACTIONROOT_ISRUNNABLE_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"
template bool CThing::GetTC<const CTCPerceiveThing>(const CTCPerceiveThing**);
