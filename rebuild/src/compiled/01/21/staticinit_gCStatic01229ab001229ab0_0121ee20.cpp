// `dynamic initializer for 'CTCShapeManager::RegisteredInstantiations'' (0x013BAD80): the constructor folds to static zero data, then registers the
//   destructor thunk 0x01229AB0 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EE20, 12 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer; the constructor 0x00762090 pushes this.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x01229AB0. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCShapeManager.h"

std::vector<CTCShapeManager*> CTCShapeManager::RegisteredInstantiations;   // 0x013BAD80
