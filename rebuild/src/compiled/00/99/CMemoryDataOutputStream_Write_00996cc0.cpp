// Leaf: ?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#include "engine/CMemoryDataOutputStream.h"
namespace std { template<> void vector<char>::resize(unsigned int, const char&); }
void CMemoryDataOutputStream::Write(const void* data, long size)
{
    if (size > 0) {
        __int64 end = (__int64)CurrentPosition + size;
        if (end >= 0 && end <= 0x7fffffff) {
            unsigned long newEnd = CurrentPosition + size;
            if (newEnd > Data.size()) Data.resize(newEnd, char());
            memcpy(Data.GetAsCArray() + CurrentPosition, data, size);
            CurrentPosition += size;
        }
    }
}