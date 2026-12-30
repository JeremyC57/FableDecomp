// CCountedPointer<CLipSyncDataBank>::DeleteData(void* data) -- the counted pointer's deleter: `delete (T*)data`, null-guarded, through the virtual destructor
// Leaf: ?DeleteData@?$CCountedPointer@VCLipSyncDataBank@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00991E10, 11 bytes; only its address is used: Reset 0x00992220 stores it in the count block.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on a polymorphic T, as landed 0x0085A5A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileAsync.h"
#include "engine/CLipSyncDataBank.h"

template void FABLE_FASTCALL CCountedPointer<CLipSyncDataBank>::DeleteData(void*);
