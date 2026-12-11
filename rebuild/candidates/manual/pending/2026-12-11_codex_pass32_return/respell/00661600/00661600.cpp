// Leaf: ?IsThingPerceived@CTCPerceiveThing@@QBE_NXZ
// Flags: none
// FableWin's security sweep calls this predicate. Its retail owner tests sight, then smell.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"

// The retail awareness wrappers pass this predicate as a member pointer. Taking its
// address emits the shared inline body as a selectable owner for independent grading.
typedef bool (CTCPerceiveThing::*PerceptionPredicate)() const;
extern const PerceptionPredicate IsThingPerceivedOwner = &CTCPerceiveThing::IsThingPerceived;
