// std::vector<CBrainBehaviour>::operator=(const vector&) -- STLport vector assignment of 12-byte CBrainBehaviour records: reallocate when the source outgrows the capacity, else copy over the live elements and copy-construct the tail; returns *this
// Leaf: ??4?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00462B4E, length 273 bytes; size-optimised def TU.
// Identity: the manifest label "CActiveFile::CopyAssign_12" is propagated. Single caller is CBrainDef::operator=
//          @ 0x00462B15 (slot 19 of vtable 0x0123520C = CBrainDef), which assigns the vector at retail +0x3c =
//          Behaviours (landed source 00/46/CBrainDef_operator_00462b15.cpp names this callee). PDB
//          CBrainBehaviour is 12 bytes: Name (CDefString, a 4-byte string-table index), Priority, ScriptAIPriority.
// Form: as row 0x004E5F70 (the same template function), the types as in row 0x00466B37, shared headers.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_containers.h"
class CBrainBehaviour {                                            // Ego_r.pdb, 12 bytes (opaque here)
public:
    unsigned char _body[12];
};
#pragma optimize("s", on)
template std::vector<CBrainBehaviour, std::allocator<CBrainBehaviour> > & std::vector<CBrainBehaviour, std::allocator<CBrainBehaviour> >::operator=(std::vector<CBrainBehaviour, std::allocator<CBrainBehaviour> > const &);
