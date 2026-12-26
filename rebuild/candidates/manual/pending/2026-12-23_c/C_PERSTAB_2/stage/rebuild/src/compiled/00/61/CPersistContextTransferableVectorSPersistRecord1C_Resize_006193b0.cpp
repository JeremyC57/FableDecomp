// CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long size) -- resizes the transferred vector, new markers default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006193B0, 103 bytes, `ret 4`. Slot 1 of the class table 0x01257164 (RTTI .?AV?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@).
// Callees: vector<CUIMiniMapMarker>::resize(size_type, const T&) 0x00619050, CCharString::CCharString(const char*, long) 0x0099EBF0 on "" 0x0122D70E, ~CCharString 0x0099EAE0.
// Shape: the two-argument resize called directly with a default marker, so the TransVector load (+0x04) comes after the argument pushes; only the marker's string is destroyed afterwards.
// Class (account C, 2026-12-26): on engine/CPersistContext_TransferableVector.h and engine/CTCInventoryMap.h, without its own copies of the classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"
#include "engine/CPersistContext_TransferableVector.h"

template <> void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::resize(unsigned int size, const CTCInventoryMap::CUIMiniMapMarker& value);   // 0x00619050, out of line

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}

template void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::Resize(long size);
