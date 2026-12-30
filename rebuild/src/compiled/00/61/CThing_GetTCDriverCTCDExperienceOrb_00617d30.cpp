// CThing::PeekTCDriver<const CTCDRegionExit>(const CTCDRegionExit**) const -- the region exit driver of a thing that has one
// Leaf: ??$PeekTCDriver@$$CBVCTCDRegionExit@@@CThing@@QBE_NPAPBVCTCDRegionExit@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00617D30.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTCDRIVER_PLAIN_INLINE
#define FABLE_RETAIL_CTCDRIVERBASE
#include "engine/CThing.h"
#include "engine/CTCDRegionExit.h"
template bool CThing::PeekTCDriver<const CTCDRegionExit>(const CTCDRegionExit** result) const;
