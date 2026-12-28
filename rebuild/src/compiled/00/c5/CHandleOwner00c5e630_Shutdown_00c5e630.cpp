// CSalOutputKS::Release() -- release the buffer, then close the device handle
// Leaf: ?Release@CSalOutputKS@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E630, 32 bytes.
// Name: symbol of the GameCODA 2.10 SDK (CODAApi.lib, SalOutputKS.obj); no PDB covers this library. The SDK body has the same 32 bytes; slot 2 of the class table 0x012B914C.
// Callees: ReleaseBuffer through slot 5, CloseHandle (IAT 0x0143FE30, CSalFile::Close expanded).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23   // the slot order of Fable.exe
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputKS.h"

void CSalOutputKS::Release()
{
    ReleaseBuffer();
    m_filter.Close();
}
