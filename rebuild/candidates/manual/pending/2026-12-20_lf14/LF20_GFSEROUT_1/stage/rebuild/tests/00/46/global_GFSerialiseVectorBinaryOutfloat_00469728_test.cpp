// Test for 0x00469728: GFSerialiseVectorBinaryOut<ECreatureGeneratorGenerateType> writes the element count, then each 4-byte element as a long (CDataOutputStream::WriteSLONG).
// LF20_GFSEROUT_1: the row is now the template instance (was the free stand-in GFSerialiseVectorBinaryOut_float); same spy, same pass line.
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

enum ECreatureGeneratorGenerateType { GENERATE_NORMAL };
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);

struct SRetailVector { long* first; long* last; long* end; };   // STLport vector layout: start, finish, end of storage

int main(void)
{
    long data[3] = { 10, 20, 30 };
    SRetailVector v = { &data[0], &data[3], &data[3] };
    CDataOutputStream s = { 0, -1, 0, 0 };
    GFSerialiseVectorBinaryOut<ECreatureGeneratorGenerateType>(s, *(std::vector<ECreatureGeneratorGenerateType, std::allocator<ECreatureGeneratorGenerateType> >*)&v);
    if (s.seenCount == 3 && s.elemCnt == 3 && s.elemSum == 60)
        printf("GFSERIALISE_VECTOR_FLOAT_TEST PASS\n");   // the catalog PassPattern of this row
    else
        printf("FAIL count=%d cnt=%d sum=%d\n", s.seenCount, s.elemCnt, s.elemSum);
    return 0;
}
