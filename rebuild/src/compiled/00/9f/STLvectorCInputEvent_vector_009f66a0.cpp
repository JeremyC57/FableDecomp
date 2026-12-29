// public: __thiscall std::vector<class CInputEvent, class std::allocator<class CInputEvent>>::vector<class CInputEvent, class std::allocator<class CInputEvent>>(class std::vector<class CInputEvent, class std::allocator<class CInputEvent>> const &)
// Leaf: ??0?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F66A0.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_CINPUTEVENT_COPY
#include "stlport/fable_containers.h"
#include "engine/CInputEvent.h"
template std::vector<CInputEvent, std::allocator<CInputEvent> >::vector(std::vector<CInputEvent, std::allocator<CInputEvent> > const &);
