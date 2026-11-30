// CPersistContext_TransferableVector<float>::TransferIn(CPersistContext&, CStringParser&, long) -- parses element `index` of the float vector through a default-constructed CPersistTraits<float> (0x0040F7E0)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@M@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
#define FABLE_RETAIL_CPERSISTTRAITS
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
// The float traits reader is out of line in retail (0x0040F7E0, its own landed row): declared only.
template <> void CPersistTraits<float>::TransferIn(CPersistContext& context, CStringParser& parser, float& value);   // 0x0040F7E0
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<float>::TransferIn(CPersistContext&, CStringParser&, long);
