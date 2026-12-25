// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXJ@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}
template void CPersistContext_TransferableVector<CDefString>::Resize(long);
