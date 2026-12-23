// `dynamic initializer for 'CUserProfileManager::PClass'' (0x013B7D4C): the constructor folds to static zero data, then registers the
//   destructor thunk 0x012288D0 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01219EB0, 12 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer / atexit destructor.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x012288D0. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PCLASS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "fable_user_profile.h"

CCountedPointer<CUserProfileManager> CUserProfileManager::PClass;   // 0x013B7D4C
