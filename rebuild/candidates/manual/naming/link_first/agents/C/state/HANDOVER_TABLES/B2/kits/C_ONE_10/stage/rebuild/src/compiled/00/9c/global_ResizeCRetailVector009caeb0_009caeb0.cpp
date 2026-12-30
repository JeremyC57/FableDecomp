// std::vector<NGameText::CDataBankEntry*>::resize(unsigned int, const T&) -- 4-byte elements: shrinking copies the (empty) tail down with memmove through the inlined helper and moves `last`, growing calls _M_fill_insert @ 0x009CAA30 at the end
// Leaf: ?resize@?$vector@PAVCDataBankEntry@NGameText@@V?$allocator@PAVCDataBankEntry@NGameText@@@std@@@std@@QAEXIABQAVCDataBankEntry@NGameText@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CAEB0, oracle length 87 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov edx,[n] ; push esi ; push edi ; mov edi,ecx ; mov eax,[edi+4] ; mov esi,[edi] ; mov ecx,eax ; sub ecx,esi ; sar ecx,2 ; cmp edx,ecx ; jae G ; cmp eax,eax ; lea ecx,[esi+edx*4] ; jne M ; mov eax,ecx ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; M: mov esi,eax ; sub esi,eax ; push esi ; push eax ; push ecx ; call memmove ; add esp,0Ch ; add eax,esi ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; G: mov esi,[value] ; push esi ; sub edx,ecx ; push edx ; push eax ; mov ecx,edi ; call _M_fill_insert ; pop edi ; pop esi ; ret 8
// Retail vector resize for 4-byte scalars: when the new size is smaller, `erase(begin() + n,
// end())` is inlined as the copy-down helper -- `if (last != end)` is kept although both are
// the end pointer (`cmp eax,eax`), the tail is moved with memmove (@ 0x00BFEAE6) and the new end
// is the destination plus the byte count -- followed by the store of `last`; otherwise
// _M_fill_insert @ 0x009CAA30 appends `n - size()` copies of the value at the end. The manifest label
// is propagated across element sizes; names are descriptive. One of 17 bodies of this shape.
#include "stlport/fable_containers.h"
namespace NGameText { class CDataBankEntry; }
template void std::vector<NGameText::CDataBankEntry*>::resize(unsigned int, NGameText::CDataBankEntry* const&);
