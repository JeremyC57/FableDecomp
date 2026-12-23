// `dynamic initializer for 'NTCScriptedControl::CActionTalkBase::DefaultCameraTags'' (0x013BAD18): the constructor folds to static zero data, then registers the
//   destructor thunk 0x01229990 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EC80, 12 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer; 0x007167E0 fills it.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x01229990. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

std::vector<CSubtitledMessage::CCameraTag> NTCScriptedControl::CActionTalkBase::DefaultCameraTags;   // 0x013BAD18
