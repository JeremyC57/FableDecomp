// Test for 0x004E95F5: GFSerialiseVectorBinaryOut<CDefString> writes the element count, then each 4-byte element as a long (CDataOutputStream::WriteSLONG).
#include <stdio.h>

// Spy for CDataOutputStream::WriteSLONG (0x00993EB0): the first call carries the count, the rest the elements.
class CDataOutputStream { public:
    int  calls;
    int  seenCount;
    int  elemSum;
    int  elemCnt;
    void WriteSLONG(long value);
};
void CDataOutputStream::WriteSLONG(long value) { if (calls++ == 0) seenCount = value; else { elemSum += value; ++elemCnt; } }

class CDefString;                                // engine/CDefString.h: only named here (the vector is passed by reference)
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, const std::vector<T, std::allocator<T> >& value);

struct SRetailVector { long* first; long* last; long* end; };   // STLport vector layout: start, finish, end of storage

int main(void)
{
    long data[3] = { 10, 20, 30 };
    SRetailVector v = { &data[0], &data[3], &data[3] };
    CDataOutputStream s = { 0, -1, 0, 0 };
    GFSerialiseVectorBinaryOut<CDefString>(s, *(const std::vector<CDefString, std::allocator<CDefString> >*)&v);
    if (s.seenCount == 3 && s.elemCnt == 3 && s.elemSum == 60)
        printf("GFSERIALISE_VECTOR_FLOAT_TEST PASS\n");   // the catalog PassPattern of this row
    else
        printf("FAIL count=%d cnt=%d sum=%d\n", s.seenCount, s.elemCnt, s.elemSum);
    return 0;
}
