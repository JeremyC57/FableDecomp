// CPersistContext::Transfer<CEngineGraphic>(CEngineGraphic&) -- one-argument transfer helper (member template; see the landed 0x00431061 Transfer<float>):
//   CheckCRC("") (0x00404500, the empty key 0x0122D70E), then the binary load (mode 2) / save (mode 3) switch.
//   namepass: one name for 0x00451E11 -- its callers call CPersistContext::Transfer<T>; the catalog label
//   "CEngineLightingManager::UpdateShadowScene" / Transfer*_xxx was propagated or descriptive.
// source_cpp
// Literal (NF415, 2026-11-25): was the bare integer 0x122d70e (the retail VA of the pooled ""); now the literal is spelled, cast to the
//   stand-in's existing int parameter so no callee or table line changes (the callee port is T3). Retail 0x0122D70E: 00 (retail's one pooled "", NF388 / NF413 b2 / NF414 b1).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00671600/respell/00451e11 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$Transfer@VCEngineGraphic@@@CPersistContext@@QAEXAAVCEngineGraphic@@@Z
// Flags: /Os /Oy-
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_ENGINE_GRAPHIC_PASS33
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template<> void CPersistContext::Transfer<CEngineGraphic>(CEngineGraphic& value)
{
    CheckCRC("");
    CPersistTraits<CEngineGraphic> traits;
    switch (Mode) {
    case MODE_LOAD_BINARY:
        traits.TransferBinaryIn(*PLoadStream,value);
        break;
    case MODE_SAVE_BINARY:
        traits.TransferBinaryOut(*PSaveStream,value);
        break;
    }
}
