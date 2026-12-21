// Test for 0x00465820: GFSerialiseVectorBinaryOut<CDefString> writes the element count, then each def-string index as a long (WriteSLONG).
// LF20_GFSEROUT_1: the row is now the template instance (was the free stand-in GFSerialiseVectorBinaryOut_float); same values, same pass line.
// Shared headers: engine/CDataOutputStream.h (the spy defines its WriteSLONG); CDefString is only named.
#include <stdio.h>
#include "engine/CDataOutputStream.h"
class CDefString;   // engine/CDefString.h: the 4-byte table-index class (only named here)
static int g_calls, g_seenCount, g_elemSum, g_elemCnt;
void CDataOutputStream::WriteSLONG(long value) { if (g_calls++ == 0) g_seenCount = value; else { g_elemSum += value; ++g_elemCnt; } }
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);
struct SRetailVector { long* first; long* last; long* end; };   // STLport vector layout: start, finish, end of storage
int main(void)
{
    long data[3] = { 10, 20, 30 };   // three CDefString table indices
    SRetailVector v = { &data[0], &data[3], &data[3] };
    static char streamBytes[sizeof(CDataOutputStream)];
    g_calls = 0; g_seenCount = -1; g_elemSum = 0; g_elemCnt = 0;
    GFSerialiseVectorBinaryOut<CDefString>(*(CDataOutputStream*)streamBytes, *(std::vector<CDefString, std::allocator<CDefString> >*)&v);
    if (g_seenCount == 3 && g_elemCnt == 3 && g_elemSum == 60)
        printf("GFSERIALISE_VECTOR_FLOAT_TEST PASS\n");   // the catalog PassPattern of this row
    else
        printf("FAIL count=%d cnt=%d sum=%d\n", g_seenCount, g_elemCnt, g_elemSum);
    return 0;
}
