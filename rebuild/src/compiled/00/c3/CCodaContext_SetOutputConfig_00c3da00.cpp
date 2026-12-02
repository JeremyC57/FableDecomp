// Leaf: ?SetOutputConfig@CCodaContext@@QAE_NW4COUTPUTCONFIG@@H@Z
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
bool CCodaContext::SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation)
{
    int error = m_pSal->SetOutputConfig(config, speakerSeparation);
    if (!error) {
        SetValidSpeakers(config);
        m_ffUpdate |= 0x8e02;
        return true;
    }
    CODA.SetError(error);
    return false;
}
