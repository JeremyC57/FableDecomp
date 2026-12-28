// std::_Construct(CCardDef*, const CCardDef&) -- STLport 4.6 _construct.h: copies a card definition to the place
// Leaf: ??$_Construct@VCCardDef@@V1@@std@@YIXPAVCCardDef@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC08A, 37 bytes, arguments in ecx and edx, compiled for size; nine calls, among them 0x004FA2F0 and 0x004FA376 in _M_fill_insert 0x004FA277.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// The copy constructor of CCardDef is the compiler's own (both PDBs), expanded here; class table 0x01243A44.
// Callee: CParentDefClassBase copy constructor 0x0046EE98.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardDef.h"

template void FABLE_FASTCALL std::_Construct<CCardDef, CCardDef>(CCardDef*, const CCardDef&);
