#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CArray.h"

class COpinionSet {                     // the class of all three PDBs; no shared header exists yet
public:
    void TransferBinaryIn(CMemoryDataInputStream& stream);
protected:
    CArray<float> OpinionValues;        // +0x00
};

void COpinionSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULONG();
    OpinionValues.resize(count, 1.0f);
    stream.Read(OpinionValues.GetAsCArray(), OpinionValues.size() * sizeof(float));
}
