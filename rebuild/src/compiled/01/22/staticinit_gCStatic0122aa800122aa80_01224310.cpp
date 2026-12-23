// `dynamic initializer for 'CSuspendableProcessMicrothread::ProcessStack'' (0x013D2828): the constructor folds to static zero data, then registers the
//   destructor thunk 0x0122AA80 with _atexit 0x004012BC.
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224310, 12 bytes
// Name of the static: Ego_d exact private static; Ego_r dynamic initializer / atexit destructor.
// Initializer / atexit pair unit (form of the landed 0x0121A3B0 / 0x01228BF0): the unit defines the real static, so its `_$E2` is the
//   thunk row 0x0122AA80. The former generated stand-in class and object are gone.
#define FABLE_RETAIL_MICROTHREAD_PROCESS_STACK_PASS30
#include "engine/CSuspendableProcessMicrothread.h"

std::vector<CSuspendableProcessMicrothread*> CSuspendableProcessMicrothread::ProcessStack;   // 0x013D2828
