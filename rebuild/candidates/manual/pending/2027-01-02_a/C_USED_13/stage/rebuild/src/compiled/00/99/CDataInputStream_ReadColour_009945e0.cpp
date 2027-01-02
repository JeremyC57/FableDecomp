// CDataInputStream::ReadColour() -- read a 4-byte CRGBColour from the stream (zero colour if the position would leave [0, 0x7FFFFFFF]) and return it by value
// Leaf: ?ReadColour@CDataInputStream@@QAE?AVCRGBColour@@XZ
// Name: FableWin.pdb / Ego_r.pdb ?ReadColour@CDataInputStream@@QAE?AVCRGBColour@@XZ (hidden result, `ret 4`); the callers 0x00B068F0,
//   0x00B193D0 and 0x00AC0010 push the result address (`lea ; push ; call`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009945E0, length 138 bytes (`ret 4`: the hidden result pointer).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (landed) when the current source
// chunk holds fewer than 4 bytes.
// Layout: engine/CDataInputStream.h FABLE_RETAIL_CDATAINPUTSTREAM (the inline Read; StreamPos +4, CurrentSourcePtr +0x0c,
//   SourceChunkBytesRemaining +0x14). Re-modelled 2026-11-03 (landing h): the row used to define it on a local CDataInputStreamReader.
// Shape: the inlined Read(buffer, size) of the landed TransferBinaryIn family (0x007AD7F0: 64-bit position range check
// through an inline predicate, chunk memcpy, `+=` bookkeeping). The colour is read into four zeroed bytes and the result built from them, red, green,
// blue, alpha (stores +2, +1, +0, +3): FableWin.exe writes the four zeros itself, without a constructor, and calls ??0CRGBColour@@QAE@EEEE@Z for the result.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"

#include "engine/CRGBColour.h"

CRGBColour CDataInputStream::ReadColour()
{
    unsigned char colour[4] = { 0, 0, 0, 0 };     // blue, green, red, alpha
    Read(colour, 4);
    return CRGBColour(colour[2], colour[1], colour[0], colour[3]);
}
