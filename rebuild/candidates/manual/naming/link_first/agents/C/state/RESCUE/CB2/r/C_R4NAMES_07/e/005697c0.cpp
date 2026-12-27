// Leaf: ?resize@?$vector@HV?$allocator@H@std@@@std@@QAEXIABH@Z
// void std::vector<int, std::allocator<int>>::resize(unsigned int, int const &) -- 4-byte elements: shrinking copies the (empty) tail down with memmove through the inlined helper and moves `last`, growing calls InsertN @ 0x005686C0 at the end
//   Was the stand-in label: CRetailVector_005697c0::resize(unsigned long, const T&) -- 4-byte elements: shrinking copies the (empty) tail down with memmove through the inlined helper and moves `l...
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005697C0, oracle length 87 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov edx,[n] ; push esi ; push edi ; mov edi,ecx ; mov eax,[edi+4] ; mov esi,[edi] ; mov ecx,eax ; sub ecx,esi ; sar ecx,2 ; cmp edx,ecx ; jae G ; cmp eax,eax ; lea ecx,[esi+edx*4] ; jne M ; mov eax,ecx ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; M: mov esi,eax ; sub esi,eax ; push esi ; push eax ; push ecx ; call memmove ; add esp,0Ch ; add eax,esi ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; G: mov esi,[value] ; push esi ; sub edx,ecx ; push edx ; push eax ; mov ecx,edi ; call InsertN ; pop edi ; pop esi ; ret 8
// Retail vector resize for 4-byte scalars: when the new size is smaller, `erase(begin() + n,
// end())` is inlined as the copy-down helper -- `if (last != end)` is kept although both are
// the end pointer (`cmp eax,eax`), the tail is moved with memmove (@ 0x00BFEAE6) and the new end
// is the destination plus the byte count -- followed by the store of `last`; otherwise
// InsertN @ 0x005686C0 appends `n - size()` copies of the value at the end. The manifest label
// is propagated across element sizes; names are descriptive. One of 17 bodies of this shape.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x00569B30 keeps `?resize@?$vector@UCQuestActivityRecord@@@std@@QAEXIABUCQuestActivityRecord@@@Z`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ?resize@?$vector@HV?$allocator@H@std@@@std@@QAEXIABH@Z as a pick-any COMDAT in the landed row 0x00569AF0 (CPersistContextTransferableVectorint_Resize_00569af0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template void std::vector<int, std::allocator<int> >::resize(unsigned int, int const &);
