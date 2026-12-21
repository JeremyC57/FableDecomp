// Test for 0x00475DC7: GFSerialiseVectorBinaryOut<C2DVector> writes the element count (WriteSLONG), then each 8-byte vector (Write2DVector).
// LF20_GFSEROUT_1: the row is now the template instance (was the free stand-in GFSerialiseVectorBinaryOut_C2DVector); same values, same pass line.
// Shared header engine/CDataOutputStream.h (the spy defines its two writers); C2DVector is the test's two-float element, as at HEAD.
#include <cstdio>
#include "engine/CDataOutputStream.h"
class C2DVector { public: float x; float y; };
static int g_seenCount, g_elemSum;
void CDataOutputStream::WriteSLONG(long value) { g_seenCount = value; }
void CDataOutputStream::Write2DVector(const C2DVector& v) { g_elemSum += (int)v.x + (int)v.y; }
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);
struct SRetailVector { C2DVector* first; C2DVector* last; C2DVector* end; };
int main()
{
    C2DVector data[3];
    data[0].x = 10; data[0].y = 1;
    data[1].x = 20; data[1].y = 2;
    data[2].x = 30; data[2].y = 3;
    SRetailVector v = { &data[0], &data[3], &data[3] };
    static char streamBytes[sizeof(CDataOutputStream)];
    g_seenCount = -1; g_elemSum = 0;
    GFSerialiseVectorBinaryOut<C2DVector>(*(CDataOutputStream*)streamBytes, *(std::vector<C2DVector, std::allocator<C2DVector> >*)&v);
    if (g_seenCount == 3 && g_elemSum == 66)
        printf("GFSERIALISE_C2DVECTOR_475DC7_PASS\n");
    else
        printf("FAIL count=%d sum=%d\n", g_seenCount, g_elemSum);
    return 0;
}
