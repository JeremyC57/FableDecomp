// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template<class T> void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CDefString>::TransferIn(CPersistContext&, CStringParser&, long);
