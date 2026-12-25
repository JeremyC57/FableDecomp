// CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long) -- resize the transferred vector, new markers default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006193B0, 103 bytes (+ int3 padding), `ret 4`. Vtable 0x01257164 slot 1.
// Callees: vector::resize(size_type, const T&) 0x00619050, CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0.
// Shape: the two-argument resize called directly with a default marker, so the TransVector load (+0x04) comes after the argument pushes
//   (an inlined one-argument resize(n) reads it first).
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
class CPersistContext;
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CTCInventoryMap.h"
#include "engine/CPersistContext_TransferableVector.h"

template<class T> void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}
template void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long);
