// CPersistContext_TransferableVector<CHeroLogBook::CHeroLogBookEntry::ECategory>::Resize(long size) -- resize the transferred vector, filling with the enum's zero
// Leaf: ?Resize@?$CPersistContext_TransferableVector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619470, thiscall, `ret 4`; slot 1 of the class's vtable 0x012571A0 (RTTI).
// Name: FableWin.pdb (one PDB). The template's int instance is the landed 0x00569AF0, with the same body.
// Callees: std::vector<ECategory>::resize(n, const T&) 0x00619000, out of line.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CHeroLogBook.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}
template void CPersistContext_TransferableVector<CHeroLogBook::CHeroLogBookEntry::ECategory>::Resize(long);
