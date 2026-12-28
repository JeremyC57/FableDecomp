// CPersistContext_TransferableVector<bool>::Resize(long) -- resizes the transferred vector of bool to the given count, filling with bool()
// Flags:
// Leaf: ?Resize@?$CPersistContext_TransferableVector@_N@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDD0A0, 27 bytes, thiscall, `ret 4`.
// Model: engine/CPersistContext_TransferableVector.h (slot 1 of the interface; member TransVector +0x04) and engine/CPersistTraits.h
//   (DefaultVal, value-initialised by the default constructor). Was a private model of both and of std::vector in this file.
// Callee: std::vector<bool>::resize 0x00467686 (called: FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE), a size body:
//   FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 gives it (and its erase 0x004676BB) the mode of its home; _M_fill_insert
//   is only declared. Retail's vector<bool> is a plain byte vector.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_compiler.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template<class T> void CPersistContext_TransferableVector<T>::Resize(long size)
{
    CPersistTraits<T> traits;
    TransVector->resize(size, traits.DefaultVal);
}
template void CPersistContext_TransferableVector<bool>::Resize(long);
