// CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long size) -- resize the wrapped vector, new elements default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaWaveDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F28550, 99 bytes; slot 1 of the class table 0x012FB598.
// Name: Ego_r.pdb 0x00F92040 and FableWin.pdb 0x03B60E70.
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0, the end-of-storage proxy of the member vector 0x00F285C0, vector<CArenaWaveDef>::resize 0x00F28100,
//   vector<CArenaCreatureDef>::~vector 0x00F25CE0, CResource::~CResource 0x009FC550.
// Class: engine/CArenaWaveDef.h with the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENACREATUREDEF_IMPLICIT_DTOR
#include "engine/CArenaWaveDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
// Declared only: Fable.exe calls the constructor of the end-of-storage proxy, 0x00F285C0.
template<> _STLP_alloc_proxy<CArenaCreatureDef*, CArenaCreatureDef, allocator<CArenaCreatureDef> >::_STLP_alloc_proxy(const allocator<CArenaCreatureDef>&, CArenaCreatureDef*);
}

inline CArenaWaveDef::CArenaWaveDef() { }

template void CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long);
