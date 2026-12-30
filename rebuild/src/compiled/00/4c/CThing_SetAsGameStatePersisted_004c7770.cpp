// CThing::SetAsActivated(bool activated) -- sets the flag Activated (bit 3 of +0x91)
// Leaf: ?SetAsActivated@CThing@@QAEX_N@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004C7770, 28 bytes.
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"

void CThing::SetAsActivated(bool activated)
{
    Activated = activated;
}
