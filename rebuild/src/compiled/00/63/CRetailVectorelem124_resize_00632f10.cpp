// CRetailVector_elem124::resize(unsigned long, const T&) -- Erase @ 0x00632F80 of the tail or _M_fill_insert @ 0x00632FF0 of the missing elements (124-byte elements, signed size)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00632F10, oracle length 105 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; mov ebx,[ecx+4] ; push esi ; push edi ; mov edi,[ecx] ; mov eax,ebx ; sub eax,edi ; push 0x7c ; cdq ; pop esi ; idiv esi ; mov esi,[n] ; cmp esi,eax ; jae G ; lea eax,[esi+esi*2] ; push ebx ; lea eax,[edi+eax*4] ; push eax ; call Erase ; jmp R ; G: mov ebx,[ecx+4] ; push [value] ; mov eax,ebx ; sub eax,edi ; push 0x7c ; pop edi ; cdq ; idiv edi ; sub esi,eax ; push esi ; push ebx ; call _M_fill_insert ; R: pop edi ; pop esi ; pop ebx ; ret 8
// Retail vector resize for 124-byte elements: the size is a signed element count (`cdq / idiv`),
// `n` below it erases the tail through Erase(first + n, last) @ 0x00632F80, otherwise
// _M_fill_insert(last, n - size, value) @ 0x00632FF0 appends the missing elements (the size is
// re-derived from the re-read `last`). The manifest label (`CArray<...>::push_back`) is
// propagated. One of 9 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/00632f10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?resize@?$vector@VCUIStateDef@NUISystem@@V?$allocator@VCUIStateDef@NUISystem@@@std@@@std@@QAEXIABVCUIStateDef@NUISystem@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"

template void std::vector<NUISystem::CUIStateDef>::resize(unsigned, const NUISystem::CUIStateDef&);
