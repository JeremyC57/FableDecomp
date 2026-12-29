// CSalPlatform::SetSWOutputConfig() -- set the software mixer up for the speakers the system reports, or for the next smaller configuration that opens; stereo when there is no output configuration object
// Leaf: ?SetSWOutputConfig@CSalPlatform@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F710, length 68 bytes.
// Name: SDK 2.10 (CODAApi.lib, SalPlatform.obj). The two callees exist only in the older fork (descriptive names):
//   SetSWOutputConfig(COUTPUTCONFIG) @ 0x00C3F110, GetFallbackOutputConfig(COUTPUTCONFIG) @ 0x00C3F280 (0 ends the chain).
// Shape: `if (!config) return SetSWOutputConfig(C_OUTPUT_STEREO);` passes the callee's al straight through (`call ; pop edi ;
// ret`); the loop has `mov al,1` / `xor al,al` tails.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS   // the SDK class CCodaObject (engine/CCodaObject.h)
#define FABLE_RETAIL_CSALPLATFORM_SW_OUTPUT_FALLBACK
#include "engine/CSalPlatform.h"
#include "engine/CSalOutputConfig.h"

bool CSalPlatform::SetSWOutputConfig()
{
    if (m_pOutputConfig != 0) {                   // the loop is the fall-through block, the null case sits last
        COUTPUTCONFIG config = m_pOutputConfig->Get();
        while (config != C_OUTPUT_NONE) {
            if (SetSWOutputConfig(config))
                return true;
            config = GetFallbackOutputConfig(config);
        }
        return false;
    }
    return SetSWOutputConfig(C_OUTPUT_STEREO);
}
