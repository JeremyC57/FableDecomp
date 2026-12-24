// Byte-exact reconstruction of retail 0x00475e92
// Leaf: ?resize@?$vector@U?$pair@KVCDefString@@@std@@V?$allocator@U?$pair@KVCDefString@@@std@@@2@@std@@QAEXIABU?$pair@KVCDefString@@@2@@Z
// CArray<std::pair<long,long> >::resize  (manifest labels it "push_back";
// the body is the classic resize(_Newsize, const T&) dispatch).
//
// Retail disasm:
//   mov edx,[ecx]          ; _First   (this+0x00)
//   mov eax,[esp+4]        ; _Newsize (stack arg 1)
//   push esi; push edi
//   mov esi,[ecx+4]        ; _Last    (this+0x04)
//   mov edi,esi; sub edi,edx; sar edi,3   ; size() = (_Last-_First)/8
//   cmp eax,edi; jae INSERT ; _Newsize < size() -> ERASE, else INSERT
// ERASE:
//   push esi               ; end()
//   lea eax,[edx+eax*8]    ; begin()+_Newsize
//   push eax
//   call erase(begin()+_Newsize, end())      ; this in ecx (kept)
//   jmp END
// INSERT:
//   mov esi,[ecx+4]        ; _Last reloaded (end())
//   push [esp+0x10]        ; &_Val (const T& reference, one dword)
//   mov edi,esi; sub edi,edx; sar edi,3      ; size() recomputed
//   sub eax,edi            ; _Newsize - size()
//   push eax
//   push esi               ; end()
//   call _Insert_n(end(), _Newsize-size(), _Val)   ; this in ecx (kept)
// END:
//   pop edi; pop esi; ret 8
//
// Element stride is 8 bytes (std::pair<long,long>).  _Val is passed by const
// reference (single dword pushed; ret 8).  erase / _Insert_n are members of the
// same container (this in ecx), declared but not defined here so cl emits the
// direct relocation-masked calls with ecx preserved as `this`.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00469E00 of the same function)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTextureReplacementDef.h"
#pragma optimize("s", on)
#include "engine/CDefString.h"
template void std::vector<std::pair<unsigned long, CDefString>, std::allocator<std::pair<unsigned long, CDefString> > >::resize(unsigned int, std::pair<unsigned long, CDefString> const&);
