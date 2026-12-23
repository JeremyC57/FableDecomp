// CSalPlatform::GetOutputConfig() -- GameCODA: the output object's configuration, C_OUTPUT_UNKNOWN without one
// Leaf: ?GetOutputConfig@CSalPlatform@@QAE?AW4COUTPUTCONFIG@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EA60, 20 bytes, equal to GameCODA SDK 2.10 CODAApi.lib SalPlatform.obj.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
#include "engine/CSalPlatform.h"
#include "engine/CSalOutputConfig.h"

COUTPUTCONFIG CSalPlatform::GetOutputConfig()
{
    if (!m_pOutputConfig)
        return C_OUTPUT_UNKNOWN;
    return m_pOutputConfig->Get();
}
