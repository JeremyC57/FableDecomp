// CTCInventoryMagic::OnItemSelected(long, bool& handled) -- the spell screen takes no item selection: clears the caller's flag
// Leaf: ?OnItemSelected@CTCInventoryMagic@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072DD10, 10 bytes: `mov eax,[esp+8] ; mov byte [eax],0 ; ret 8` (thiscall), slot 33 of the class table 0x012668EC of
//   CTCInventoryMagic, the only place in Fable.exe that holds this address; no direct call.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CDefPointer.h"
#include "engine/CTCInventoryMagic.h"

void CTCInventoryMagic::OnItemSelected(long, bool& handled)
{
    handled = false;
}
