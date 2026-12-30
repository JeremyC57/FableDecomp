// Leaf: ?resize@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEXIABVCEnvironmentThemeDef@@@Z
// Genuine C++ reconstruction of retail 0x00476f4f
// Leaf: ?resize@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAEXIABVCEnvironmentThemeDef@@@Z
// CArray<std::pair<unsigned_long, ...> >::resize  (manifest labels it
// "push_back"; the body is the classic resize(_Newsize, const T&) dispatch,
// identical in shape to the byte-matched sibling 0x00475e92 -- only the element
// STRIDE differs: here sizeof(T) == 0xc4 (196) instead of 8).
//
// Retail disasm:
//   mov eax,[ecx+4]          ; _Last   (this+0x04)
//   push ebx
//   mov ebx,[ecx]            ; _First  (this+0x00)
//   push esi
//   sub eax,ebx              ; _Last - _First (byte span)
//   push edi
//   mov edi,0c4h             ; stride constant materialized in a register
//   cdq
//   mov esi,edi              ; divisor mirrored into esi
//   idiv esi                 ; size() = (_Last-_First)/0xc4  (signed ptrdiff)
//   mov esi,[esp+0x10]       ; _Newsize (stack arg 1, after 3 saves)
//   cmp esi,eax
//   jae INSERT               ; _Newsize >= size() -> INSERT, else ERASE
// ERASE (_Newsize < size()):
//   push [ecx+4]             ; end()
//   imul esi,esi,0c4h        ; _Newsize * stride
//   add esi,ebx              ; _First + _Newsize*stride = begin()+_Newsize
//   push esi
//   call erase(begin()+_Newsize, end())          ; this in ecx (kept)
//   jmp END
// INSERT (_Newsize >= size()):
//   mov eax,[ecx+4]          ; _Last reloaded (end())
//   sub eax,ebx              ; _Last - _First
//   cdq
//   idiv edi                 ; /0xc4 (stride still resident in edi) = size()
//   push [esp+0x14]          ; &_Val (const T& reference, one dword)
//   sub esi,eax              ; _Newsize - size()
//   push esi
//   push [ecx+4]             ; end()
//   call _Insert_n(end(), _Newsize-size(), _Val)  ; this in ecx (kept)
// END:
//   pop edi; pop esi; pop ebx; ret 8
//
// Because the element stride (0xc4) is not a power of two, cl cannot fold the
// pointer-difference divide to a shift; it materializes the sizeof constant in
// a register and emits a real signed idiv (reusing edi across both computes).
// erase / _Insert_n are members of the same container (this in ecx), declared
// but not defined so cl emits the direct relocation-masked calls with ecx
// preserved as `this`.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00477DEA of the same function)
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELOCALDETAILOBJECTDEF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CEnvironmentThemeDef.h"
template void std::vector<CEnvironmentThemeDef, std::allocator<CEnvironmentThemeDef> >::resize(unsigned int, CEnvironmentThemeDef const&);
