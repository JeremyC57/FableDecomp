// public: struct std::_List_iterator<class CMaintainedEvent, struct std::_Nonconst_traits<class CMaintainedEvent>> __thiscall std::list<class CMaintainedEvent, class std::allocator<class CMaintainedEven
// Leaf: ?insert@?$list@VCMaintainedEvent@@V?$allocator@VCMaintainedEvent@@@std@@@std@@QAE?AU?$_List_iterator@VCMaintainedEvent@@U?$_Nonconst_traits@VCMaintainedEvent@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E4A20; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00A66FD0 (CMouse::ProcessMaintainedEventsFromEvent) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?insert@?$list@VCMaintainedEvent@@@std@@QAE?AU?$_List_iterator@VCMaintainedEvent@@@2@U32@@Z.
// Model: the caller 0x00A66FD0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x009E4470 binds this address as ?InsertDefault@EventList@@QAE?AUIterator@@U2@@Z
//   0x00A669E0 binds this address as ?insert@CMaintainedEventList@@QAE?AUiterator@1@U21@@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENT_MOUSE_SETTERS
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"
enum {                                           
    INPUT_EVENT_LMB_PRESSED = 4,
    INPUT_EVENT_LMB_HELD = 5,
    INPUT_EVENT_LMB_RELEASED = 6,
    INPUT_EVENT_MMB_PRESSED = 7,
    INPUT_EVENT_MMB_HELD = 8,
    INPUT_EVENT_MMB_RELEASED = 9,
    INPUT_EVENT_RMB_PRESSED = 10,
    INPUT_EVENT_RMB_HELD = 11,
    INPUT_EVENT_RMB_RELEASED = 12,
    INPUT_EVENT_EXTRA_BUTTON_PRESSED_0 = 22,
    INPUT_EVENT_EXTRA_BUTTON_PRESSED_1,
    INPUT_EVENT_EXTRA_BUTTON_PRESSED_2,
    INPUT_EVENT_EXTRA_BUTTON_PRESSED_3,
    INPUT_EVENT_EXTRA_BUTTON_PRESSED_4,
    INPUT_EVENT_EXTRA_BUTTON_HELD_0,
    INPUT_EVENT_EXTRA_BUTTON_HELD_1,
    INPUT_EVENT_EXTRA_BUTTON_HELD_2,
    INPUT_EVENT_EXTRA_BUTTON_HELD_3,
    INPUT_EVENT_EXTRA_BUTTON_HELD_4,
    INPUT_EVENT_EXTRA_BUTTON_RELEASED_0,
    INPUT_EVENT_EXTRA_BUTTON_RELEASED_1,
    INPUT_EVENT_EXTRA_BUTTON_RELEASED_2,
    INPUT_EVENT_EXTRA_BUTTON_RELEASED_3,
    INPUT_EVENT_EXTRA_BUTTON_RELEASED_4
};

template std::_List_iterator<CMaintainedEvent, std::_Nonconst_traits<CMaintainedEvent> > std::list<CMaintainedEvent, std::allocator<CMaintainedEvent> >::insert(std::_List_iterator<CMaintainedEvent, std::_Nonconst_traits<CMaintainedEvent> >);
