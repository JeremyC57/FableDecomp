// std::sort_heap(std::pair<float,EConversationAttitude>* first, std::pair<float,EConversationAttitude>* last, CKeyPairCompareLess<float,EConversationAttitude> pred) -- order a heap of (score, attitude) pairs by repeatedly popping the front to the back
// Flags: /Gr
// Leaf: ??$sort_heap@PAU?$pair@MW4EConversationAttitude@@@std@@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@std@@YIXPAU?$pair@MW4EConversationAttitude@@@0@0V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@Z
// Name fix (NF382): was the Dinkumware-only `_Sort_heap` spelling. Retail links STLport (NF301; GOTCHAS: retail STL is
//   STLport), whose out-of-line algorithm is `sort_heap`; the only retail caller, the landed STLport __partial_sort below this
//   address, binds this spelling here (reloc_bindings). The callee keeps its landed spelling (NAME_FIXES). Same bytes.
// Retail: Fable.exe @ 0x004D15A0, 96 bytes.
// EConversationAttitude>*,int,pair<...>,CKeyPairCompareLess<float,EConversationAttitude>> 0x004D04F0
// (`__fastcall`: first ecx, hole edx, bottom + the 8-byte value + the comparator on the stack).
// Shape: STLport `sort_heap` (the 0x00777EE0 source): `for (; 1 < _Last - _First; --_Last)` popping
// through the inline __pop_heap_aux -> __pop_heap (`*_Dest = *_First`, the implicit assignment's two dword copies)
// with __adjust_heap out of line from hole 0. The popped value `_Ty(*(_Last - 1))` goes straight into the
// argument area through the pair's memberwise user copy constructor (the float through `fld`/`fstp`, the
// attitude as a dword) -- the same body as the eight landed 8-byte pair rows (0x004CD130 ...) with a float key.
// Label correction: the catalog's `_Sort_heap<std::pair<long,unsigned_long>*>` is propagated -- the key is a
// float (`fld`) and the callee is the pair<float,EConversationAttitude> __adjust_heap with a by-value
// CKeyPairCompareLess comparator (`ret 4`).
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CGlobalDef.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, EConversationAttitude> TAttitudePair;
template void __fastcall std::sort_heap(std::pair<float, EConversationAttitude>*, std::pair<float, EConversationAttitude>*, CKeyPairCompareLess<float, EConversationAttitude>);
