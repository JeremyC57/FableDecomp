// COpinionSet::TransferBinaryIn(CMemoryDataInputStream&) -- read the opinion count, size OpinionValues (zero fill) and read the floats in one block
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007020D0, length 238 bytes (`ret 4`).
// The only caller is the landed CReactionMatch_Sphere::TransferBinaryIn (0x007019A2 calls this for its Centre COpinionSet at +0x08).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, std::vector<float>::resize(n, const float&) 0x00442770.
// Leaf: ?TransferBinaryIn@COpinionSet@@QAEXAAVCMemoryDataInputStream@@@Z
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
    OpinionValues.resize(count);
    stream.Read(OpinionValues.GetAsCArray(), OpinionValues.size() * sizeof(float));
}
