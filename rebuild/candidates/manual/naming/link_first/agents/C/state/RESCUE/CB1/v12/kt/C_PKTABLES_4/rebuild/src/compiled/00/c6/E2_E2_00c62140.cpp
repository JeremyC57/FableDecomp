// CAmbientChannel::~CAmbientChannel() -- empty, but called in Fable.exe (0x00C471C0, before the item is freed)
// Leaf: ??1CAmbientChannel@@QAE@XZ
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?M@C00c62140@@QAEXXZ. Descriptive: libpk has no PDB or RTTI.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62140, 1 byte.
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#include "libpk/CAmbientTrigger.h"

CAmbientChannel::~CAmbientChannel()
{
}
