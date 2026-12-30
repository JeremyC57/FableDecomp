// std::list<std::pair<CIntelligentPointer<CThing>, CTCBase*> >::push_back(const value_type&) -- STLport list push_back: insert(end(), x), discarding the returned iterator
// Leaf: ?push_back@?$list@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@@2@@std@@QAEXABU?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD2D0, 25 bytes. Callees: list::insert(iterator, const T&) @ 0x004CCC80
// (allocates a 0x14-byte node: next, prev, then a 12-byte value = a CIntelligentPointer {vtable
// 0x01238C6C, pointer} plus a long; returns the new node's iterator through a hidden pointer, `ret 0Ch`).
// Unreferenced in the image (recovered from a mis-cut catalog row). The value type is the one of the insert it calls.
// Shape: `insert(end(), x)` -- the end iterator (the sentinel pointer at +0) is built in its argument slot
// through the iterator's user copy constructor (`push ecx ; mov eax,esp ; mov [eax],edx`), and the
// discarded iterator result is homed in the dead `x` argument slot (`lea eax,[esp+0Ch] ; push eax`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_TCSTOBEREMOVED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BITSET_RESET_DECL
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
typedef std::pair<CIntelligentPointer<CThing>, CTCBase*> TPair;
template void std::list<TPair>::push_back(const TPair&);
