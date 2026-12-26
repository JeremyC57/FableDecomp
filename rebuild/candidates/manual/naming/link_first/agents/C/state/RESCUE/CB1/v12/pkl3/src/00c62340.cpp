// CAmbientTrigger::~CAmbientTrigger() -- empty, but called in Fable.exe (0x00C47170, before the item is freed)
// Leaf: ??1CAmbientTrigger@@QAE@XZ
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?M@C00c62340@@QAEXXZ. Descriptive: libpk has no PDB or RTTI.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62340, 1 byte.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#include "libpk/CAmbientTrigger.h"

CAmbientTrigger::~CAmbientTrigger()
{
}
