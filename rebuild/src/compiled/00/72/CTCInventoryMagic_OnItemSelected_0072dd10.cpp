// CTCInventoryMagic::OnItemSelected(long, bool&) -- nothing to do here: reports the selection as not handled
// Leaf: ?OnItemSelected@CTCInventoryMagic@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072DD10, 10 bytes: `mov eax,[esp+8] ; mov byte ptr [eax],0 ; ret 8`.
// Name: slot 33 of CTCInventoryMagic's vftable 0x012668EC (word 0x01266970, its only reference); slot 33 is OnItemSelected in the landed inventory classes
//   (0x005D8797, 0x005FA39C, 0x00583E26, 0x005B48A2), slots 34 and 35 are the landed OnItemSelectedInHand and OnItemDeselected. Ego_r.pdb and
//   FableWin.pdb list the override for this class. The same bytes stand once per class.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CTCInventoryMagic.h"
void CTCInventoryMagic::OnItemSelected(long itemDefIndex, bool& handled)
{
    handled = false;
}
