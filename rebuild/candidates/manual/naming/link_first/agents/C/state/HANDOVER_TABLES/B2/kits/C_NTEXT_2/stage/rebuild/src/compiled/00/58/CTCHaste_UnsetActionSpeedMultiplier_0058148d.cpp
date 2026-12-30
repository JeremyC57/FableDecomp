// CTCHaste::UnsetActionSpeedMultiplier(void* key) -- takes the multiplier of the key out and works out the speed again
// Leaf: ?UnsetActionSpeedMultiplier@CTCHaste@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0058148D, 27 bytes. FableWin.pdb: tc_haste.hpp line 17, so an inline function that the compiler wrote out.
// Callees: the erase of the multiplier map 0x0058119B, UpdateActionSpeedMultiplier 0x00800020 (private).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_CTCHASTE_UNSET_INLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHaste.h"
namespace {
void Emit(CTCHaste& haste, void* key) { haste.UnsetActionSpeedMultiplier(key); }   // Fidelity: scaffolding, not retail; the copy is written out for it
void (*const s_emit)(CTCHaste&, void*) = Emit;
}
