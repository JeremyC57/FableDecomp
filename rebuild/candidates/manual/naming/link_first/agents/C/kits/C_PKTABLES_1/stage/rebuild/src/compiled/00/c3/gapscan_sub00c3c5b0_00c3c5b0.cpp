// CCodaRefCounter::Release() -- empty; slot 1 of the class table 0x012B5860.
// Leaf: ?Release@CCodaRefCounter@@UAEXXZ
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?DoNothing_00c3c5b0@T@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C5B0, 1 byte.
// Name: the derived classes CSalBufferBase and CSalBuffer (GameCODA SDK 2.10 names) have their Release (0x00C3C450, 0x00C3C720) in this slot, so the function
//   that they override has that name. SDK 2.10 itself has no table for CCodaRefCounter (see engine/CSalBuffer.h).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

void CCodaRefCounter::Release()
{
}
