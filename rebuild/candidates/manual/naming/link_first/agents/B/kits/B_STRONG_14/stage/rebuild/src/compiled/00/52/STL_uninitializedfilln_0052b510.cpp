// std::__uninitialized_fill_n(CEntityScriptInfo* first, unsigned int n, const CEntityScriptInfo& x, const __false_type&) -- STLport uninitialized fill of n entity script persistence records into raw storage: copy-construct x into each slot in place
// Leaf: ??$__uninitialized_fill_n@PAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@IV123@@std@@YIPAVCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@PAV123@IABV123@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052B510, 153 bytes, `ret 8` (/Gr algorithm TU, explicit __fastcall here: first in
//   ecx, n in edx, then &x and the __false_type tag on the stack).
// Callers: 0x0052BCEA, 0x0052C1FB (in 0x0052C150, the vector's _M_insert_overflow) and 0x0052C3D3 (in 0x0052C300,
//   _M_fill_insert) -- the same two functions that call the landed <T*, T*> __uninitialized_copy 0x0052BBE0.
// Callees: CCharString copy 0x0099EC30, malloc 0x00BFEA0E and memmove 0x00BFEAE6 (the inline vector<unsigned char> copy
//   constructor of SaveData).
// Identity: NThingManager::CEntityRuntimePersistence::CEntityScriptInfo (Ego_r.pdb). The catalog's
//   "std::__init_range_from_CCharString" is descriptive.
// Shape: STLport 4.x `__uninitialized_fill_n(..., __false_type)` verbatim: the count runs down in a register, each pass
//   is placement new of the implicit copy constructor (CCharString copy, then the SaveData vector's _Vector_base(n, a)
//   and trivial memmove copy inline).
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template TElement* __fastcall std::__uninitialized_fill_n<TElement*,unsigned int,TElement>(TElement*, unsigned int, const TElement&, const std::__false_type&);
