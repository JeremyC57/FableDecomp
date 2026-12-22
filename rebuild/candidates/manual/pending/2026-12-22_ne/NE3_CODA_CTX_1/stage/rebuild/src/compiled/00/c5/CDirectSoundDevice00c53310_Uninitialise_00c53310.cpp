// CSalOutputConfigDs::Release() -- release the DirectSound object, leave COM and forget the configuration
// Leaf: ?Release@CSalOutputConfigDs@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C53310, length 38 bytes.
// Identity: slot 2 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines the symbol (38 bytes, the same length as retail).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputDs.h"
#include "engine/CSalOutputConfig.h"

void CSalOutputConfigDs::Release()
{
    if (m_pDs) {
        m_pDs->Release();
        CoUninitialize();
        m_pDs = 0;
        m_outputConfig = C_OUTPUT_UNKNOWN;
    }
}
