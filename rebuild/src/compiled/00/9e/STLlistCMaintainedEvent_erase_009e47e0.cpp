// std::list<CMaintainedEvent>::erase(iterator position) -- STLport 4.6 _list.h: unlink the node, destroy the event, free the node,
//   return the next position
// Leaf: ?erase@?$list@VCMaintainedEvent@@V?$allocator@VCMaintainedEvent@@@std@@@std@@QAE?AU?$_List_iterator@VCMaintainedEvent@@U?$_Nonconst_traits@VCMaintainedEvent@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E47E0, 45 bytes, thiscall.
// Identity: STLport 4.6 list::erase(iterator), spelt as its binder CMouse::ProcessMaintainedEventsFromEvent 0x00A66FD0 binds it
//   (reloc_bindings) and emits it as a pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_containers.h list under the binder's opt-ins (FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE ...) over
//   engine/CMaintainedEvent.h / engine/CInputEvent.h, explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to the
//   binder's copies (5 / 5 shared COMDATs).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENT_MOUSE_SETTERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
template std::list<CMaintainedEvent>::iterator std::list<CMaintainedEvent>::erase(std::list<CMaintainedEvent>::iterator);
