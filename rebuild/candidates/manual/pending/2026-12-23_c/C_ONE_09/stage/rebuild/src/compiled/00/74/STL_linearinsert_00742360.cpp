// void std::__linear_insert<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>>(std::pair<unsigned long, CTCCreatureModeManager::
// Leaf: ??$__linear_insert@PAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@std@@U12@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@std@@YIXPAU?$pair@KVCRegisteredModeInfo@CTCCreatureModeManager@@@0@0U10@V?$CKeyPairCompareLess@KVCRegisteredModeInfo@CTCCreatureModeManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742360, 99 bytes (+13 int3), `ret 0Ch` (link-time __fastcall: first in ecx, last in
//   edx, the 8-byte value and the empty comparator on the stack).
// Callee: __unguarded_linear_insert(last, val, comp) @ 0x0073CFC0 (__fastcall, out of line, `ret 0Ch`).
// Caller: the landed __insertion_sort 0x00743430 (it calls this address for every element after the first).
// Label: the manifest's "InsertionSort_Pair_Step" is descriptive; the body is STLport `__linear_insert` (value by value).
// Element: the 8-byte pair of the CTCCreatureModeManager mode registry (CVectorMap<unsigned long, CRegisteredModeInfo>).
// Shape: `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- the pair's assignment is not trivial to STLport's type traits (user
//   copy constructor), so copy_backward is the random-access `__copy_backward` count loop (`n = last - first` by
//   `sar 3`, `*--result = *--last`); the else arm rebuilds the by-value pair in its outgoing argument slot.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_AUX_INLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_REGISTRY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
typedef std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> CRegisteredMode;
template void __fastcall std::__linear_insert(CRegisteredMode*, CRegisteredMode*, CRegisteredMode, CKeyPairCompareLess<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo>);
