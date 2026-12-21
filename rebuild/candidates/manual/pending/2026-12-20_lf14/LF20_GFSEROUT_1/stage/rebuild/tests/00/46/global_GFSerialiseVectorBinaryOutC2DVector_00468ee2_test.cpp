// Test for 0x00468EE2: GFSerialiseVectorBinaryOut<CRGBColour> writes the element count (WriteSLONG), then each colour (WriteColour).
// LF20_GFSEROUT_1: the row is now the template instance (was the free stand-in GFSerialiseVectorBinaryOut_C2DVector); same pass line.
// Shared headers: engine/CDataOutputStream.h (the spy defines its two writers) and engine/CRGBColour.h.
#include <stdio.h>
#include "engine/CDataOutputStream.h"
#include "engine/CRGBColour.h"
static int g_seenCount, g_elemSum;
void CDataOutputStream::WriteSLONG(long value) { g_seenCount = value; }
void CDataOutputStream::WriteColour(const CRGBColour& c) { g_elemSum += ((const unsigned char*)&c)[0]; }
namespace std { template<class T> class allocator; template<class T, class A> class vector; }
template<class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T, std::allocator<T> >& value);
struct SRetailVector { unsigned long* first; unsigned long* last; unsigned long* end; };   // 4-byte colours
int main()
{
    unsigned long data[3] = { 10, 20, 30 };   // low byte of each colour
    SRetailVector v = { &data[0], &data[3], &data[3] };
    static char streamBytes[sizeof(CDataOutputStream)];
    g_seenCount = -1; g_elemSum = 0;
    GFSerialiseVectorBinaryOut<CRGBColour>(*(CDataOutputStream*)streamBytes, *(std::vector<CRGBColour, std::allocator<CRGBColour> >*)&v);
    if (g_seenCount == 3 && g_elemSum == 60)
        printf("OK_468ee2_60\n");
    else
        printf("FAIL count=%d sum=%d\n", g_seenCount, g_elemSum);
    return 0;
}
