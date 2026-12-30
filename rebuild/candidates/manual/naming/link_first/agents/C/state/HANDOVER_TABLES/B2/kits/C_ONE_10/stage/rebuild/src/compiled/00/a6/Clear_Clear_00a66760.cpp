// CKeyboard::EmptyEventStore() -- no event is stored
// Leaf: ?EmptyEventStore@CKeyboard@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66760.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#define FABLE_RETAIL_CKEYBOARD
#include "engine/CKeyboard.h"

void CKeyboard::EmptyEventStore()
{
    NoStoredEvents = 0;
}
