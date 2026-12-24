// CDataInputStream::Read3DVector() -- reads X, Y and Z and returns the vector by value
// Leaf: ?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009950F0, 288 bytes, `ret 4` (thiscall on the stream, hidden result pointer).
// Name: Ego_r.pdb 0x00AFD0E0 and FableWin.pdb 0x03082280, public. Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (x3, the slow
//   path of the inlined Read).
// Shape: three inlined ReadFloat calls into three float locals, then the result is built from them (X through the FPU, Y and Z through
//   general registers) and its address returned. Optimised for speed, like the other 0x0099xxxx readers.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#include "engine/CDataInputStream.h"
#include "engine/C3DVector.h"

C3DVector CDataInputStream::Read3DVector()
{
    float x = ReadFloat();
    float y = ReadFloat();
    float z = ReadFloat();
    return C3DVector(x, y, z);
}
