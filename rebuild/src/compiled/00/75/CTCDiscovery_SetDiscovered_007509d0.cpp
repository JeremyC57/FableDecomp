// CTCDiscovery::SetDiscovered(bool discovered, const CThing* discoverer) -- store the flag and the discoverer (dropped when not discovered)
// Leaf: ?SetDiscovered@CTCDiscovery@@QAEX_NPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007509D0, length 90 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (x2),
// ::GetPItem @ 0x00A01B50, ::~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01237F1C = CIntelligentPointer<const CThing>.
// PDB CTCDiscovery (0x18 bytes): Discovered +0x0c, Discoverer (CIntelligentPointer<const CThing>) +0x0d
// (really unaligned: `lea ecx,[esi+0Dh]`; the pointer class is byte-packed).
// Shape: `ret 8`; the discoverer is cleared only when it is non-null and the flag is false; `Discoverer = discoverer;` goes through a
//   CIntelligentPointer<const CThing> temporary (SetPItem(other.GetPItem())), which dies through the out-of-line base destructor.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDiscovery.h"

void CTCDiscovery::SetDiscovered(bool discovered, const CThing* discoverer)
{
    if (!discovered && discoverer != 0)
        discoverer = 0;
    Discovered = discovered;
    Discoverer = discoverer;
}
