// std::_Construct(CCardPositionsDef*, const CCardPositionsDef&) -- STLport 4.6 _construct.h: copies a card position definition to the place
// Leaf: ??$_Construct@VCCardPositionsDef@@V1@@std@@YIXPAVCCardPositionsDef@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBDF1, 37 bytes, arguments in ecx and edx, compiled for size; ten calls, among them 0x004F9E75 and 0x004F9EF6 in _M_fill_insert 0x004F9DF8.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// The copy constructor of CCardPositionsDef is the compiler's own (both PDBs), expanded here; class table 0x012439DC.
// Callees: CParentDefClassBase copy constructor 0x0046EE98, vector<C2DVector> copy constructor 0x004EBE1A.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template void FABLE_FASTCALL std::_Construct<CCardPositionsDef, CCardPositionsDef>(CCardPositionsDef*, const CCardPositionsDef&);
