// CMouse::EmptyEventStore() -- forget the stored events
// Leaf: ?EmptyEventStore@CMouse@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A66B10. Name: FableWin.pdb and Ego_r.pdb.
// Layout: NoStoredEvents +0x3404.
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
void CMouse::EmptyEventStore()
{
    NoStoredEvents = 0;
}
