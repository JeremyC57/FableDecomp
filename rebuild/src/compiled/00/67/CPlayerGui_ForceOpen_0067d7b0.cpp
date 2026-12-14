//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00671600/respell/0067d7b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$CPersistTraits@VCEngineGraphic@@@@QAE@XZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_ENGINE_GRAPHIC_PASS33
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
CPersistTraits<CEngineGraphic>::CPersistTraits()
{
    DefaultVal.Type = 0;
    DefaultVal.AdditiveAlpha = false;
    DefaultVal.AnimStep = 0.0f;
    DefaultVal.BankIndex = 0;
    DefaultVal.RenderSizeX = 1.0f;
}
