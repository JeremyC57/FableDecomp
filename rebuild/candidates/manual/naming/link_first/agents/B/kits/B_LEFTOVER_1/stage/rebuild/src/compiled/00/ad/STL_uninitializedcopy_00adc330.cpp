// std::__uninitialized_copy(CVertexGroupBlock* first, CVertexGroupBlock* last, CVertexGroupBlock* result, const __false_type&) -- copy-construct a run of vertex-group blocks (group vector + group -> index map) into raw storage
// Flags: /Gr
// Leaf: ??$__uninitialized_copy@PAVCVertexGroupBlock@@PAV1@@std@@YIPAVCVertexGroupBlock@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC330, 0x7D bytes (+ int3 padding), __fastcall (first ecx, last edx),
// `ret 8` (result, the __false_type reference), returns the end of the constructed run.
// Identity: the 0x18-byte element is Ego_r.pdb CVertexGroupBlock (Groups vector<unsigned long> +0, GroupToIndexMap
// map<unsigned long, long> +0xC). Callers: vector<CVertexGroupBlock>::reserve 0x00ADCB90 and _M_insert_overflow
// 0x00ADCE60 (STLport passes the mutable `pointer` range there), so this is the <T*, T*> instantiation; the
// byte-identical 0x00ADC440 is the <const T*, T*> one used by operator= 0x00ADCA30. Catalog "Vector_CopyGroups" is
// descriptive.
// Callees: malloc @ 0x00BFEA0E (allocate(n)), memmove @ 0x00BFEAE6 (__copy_trivial of the group words),
// std::map<unsigned long, long>::map(const map&) @ 0x00A96E40.
// Shape: STLport `for (; first != last; ++first, ++cur) _Construct(&*cur, *first);` (placement-new null test) with
// CVertexGroupBlock's implicit copy constructor: the vector copy constructor inline (`_Vector_base(x.size(), a)` zeroes
// the three words, allocate (null when empty), `__copy_trivial` = `last == first ? result : memmove(...) + n`), then
// the call of the map copy constructor.
// Port: shared stlport/fable_containers.h, stlport/fable_map.h and engine/CVertexGroupBlock.h as in landed 0x00ADC190.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE                 // the map copy constructor 0x00A96E40
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template CVertexGroupBlock* std::__uninitialized_copy(CVertexGroupBlock*, CVertexGroupBlock*, CVertexGroupBlock*, const std::__false_type&);
