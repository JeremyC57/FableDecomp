// std::vector<CSoundBankEntry>::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x00460ACA, 290 bytes, thiscall, `ret 4`; size TU
// Identity: CSoundDef::operator= 0x00460A61 calls it for SoundBankEntries (Ego_r.pdb).
// Callees: _M_allocate_and_copy 0x00460BEC and _M_clear 0x00460C33, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was Assign of a made-up class Vector<Record20_00460aca>.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundDef.h"
template std::vector<CSoundBankEntry>& std::vector<CSoundBankEntry>::operator=(const std::vector<CSoundBankEntry>&);
