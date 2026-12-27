// CSalOutputMM::CSalOutputMM() -- the class table 0x012B8FCC, the mutex built in place (0x012B8FC8), no device, no buffer
// Leaf: ??0CSalOutputMM@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D750, length 48 bytes.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj); CSalPlatform::CreateSw 0x00C3F9D0 builds the class with it.
// Naming (kit C_PKTABLES_4): the self was ??0CLockedHandler_00c5d750@@QAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY   // the deleting destructor of the base that this object writes is then retail's form (0x00C572D0)
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

CSalOutputMM::CSalOutputMM()
{
    m_hWaveOut = 0;
    m_pWaveHeaderTable = 0;
    m_pBuffer = 0;
    m_nFrames = 0;
}
