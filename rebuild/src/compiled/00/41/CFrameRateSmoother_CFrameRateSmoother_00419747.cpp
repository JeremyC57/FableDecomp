// CFrameRateSmoother::CFrameRateSmoother() -- the base is constructed, the Times array starts empty
// Leaf: ??0CFrameRateSmoother@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419747, 29 bytes.
// Identity: the table it stores, 0x0122F168, is CFrameRateSmoother's (RTTI); Ego_r.pdb and FableWin.pdb have the constructor under this name. Callee: CInitBaseClass::CInitBaseClass 0x0099A310.
//   The three zeroed words at +0x08 are the array Times; the other members stay as they are.
// The unit also writes the class table and with it the deleting destructor 0x0041977D, an Option S thin row of it.
#define FABLE_RETAIL_CFRAMERATESMOOTHER_IMPLICIT_DTOR
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CFrameRateSmoother.h"
#pragma optimize("s",on)

CFrameRateSmoother::CFrameRateSmoother()
{
}
