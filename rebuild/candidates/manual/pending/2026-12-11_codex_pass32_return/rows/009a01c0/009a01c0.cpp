// Leaf: ?ExtendData@?$CBasicString@D@@IAEXK@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE_BODY
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_BASICSTRING_EXTEND_PASS32
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#include <stddef.h>
#include <string.h>
#if defined(_MSC_VER) && _MSC_VER == 1310
// The retail CRT imports array new at 00BFEB22. VC7.1 requires the array overload declaration.
void* __cdecl operator new[](size_t);
#endif
#include "engine/GFGetNextPowerOfTwo.h"
#include "fable_string.h"

template<class T>
void CBasicString<T>::ExtendData(unsigned long string_length)
{
    unsigned long byte_length = (string_length + 1) * sizeof(T);
    unsigned long aligned_length = Align(byte_length);
    if (aligned_length > DataLength) {
        unsigned long new_data_length;
        if (UseFastExtend)
            new_data_length = GFGetNextPowerOfTwo(aligned_length);
        else
            new_data_length = aligned_length;
        T* pdata;
        AllocateDataFromDataLength(new_data_length, &pdata);
        ClearStringEnd(pdata, StringLength);
        CopyAndTerminate(pdata, PData, StringLength);
        DeallocateData();
        PData = pdata;
        DataLength = new_data_length;
    }
}
template void CBasicString<char>::ExtendData(unsigned long);
