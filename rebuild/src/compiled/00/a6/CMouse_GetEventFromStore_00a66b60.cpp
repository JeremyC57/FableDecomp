// CMouse::GetEventFromStore(unsigned long) const -- the address of event store entry i
// Leaf: ?GetEventFromStore@CMouse@@IBEPBVCInputEvent@@K@Z
// NF533 (2026-11-30): the row-local class ported onto engine/CMouse.h's retail branch (FABLE_RETAIL_CMOUSE, the landed
//   0x00A66B70 EventScanStart include set): protected const, Ego_r / FableWin ?GetEventFromStore@CMouse@@IBEPBVCInputEvent@@K@Z (the
//   spelling the landed caller 0x00AB58E0 binds); EventStore +0x04, CInputEvent 0x34 bytes.
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
const CInputEvent* CMouse::GetEventFromStore(unsigned long i) const { return &EventStore[i]; }