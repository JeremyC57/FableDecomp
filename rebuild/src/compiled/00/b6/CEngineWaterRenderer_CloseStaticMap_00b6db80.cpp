// CEngineWaterRenderer::CloseStaticMap -- release sea geometry, discard async data and release loading pointers.
// Naming wave 25 (c692 queue): CIndexBuffer::Uninitialise 0x00AC1EE0 / CVertexBufferWin32::Uninitialise 0x00A63200 (Ego_r.pdb) on the PDB
//   classes (were the stand-ins CIndexBufferNative / CVertexBufferNative); the row's class is the PDB CEngineWaterRenderer (Ego_r
//   ?CloseStaticMap@CEngineWaterRenderer@@QAEXXZ; was a local CWaterStaticMap; the retail layout stays local, as 0x00B6D480 models it);
//   the engine layout headers are included under a layout alias. The Leaf line is new (the row had none).
// Retail00b6db80 178bytes. Shared donor offsets differ: HaveBackgroundSea2aa vs276, LoadingSea5fc vs5b8.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00b6db80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CloseStaticMap@CEngineWaterRenderer@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER
#include "engine/CEngineWaterRenderer.h"
#include "engine/CBankFileAsyncData.h"

void CEngineWaterRenderer::CloseStaticMap()
{
    if (HaveBackgroundSea) {
        SeaBackgroundVertexBuffer.Uninitialise();
        SeaBackgroundVertexCount = 0;
        SeaBackgroundIndexBuffer.Uninitialise();
        SeaBackgroundPolyCount = 0;
        HaveBackgroundSea = false;
    }
    if (LoadingSea.Data) {
        CBankFileAsyncData::DiscardAsyncData(LoadingSea);
        LoadingSea.ReleaseData();
        LoadingSeaEntry.ReleaseData();
    }
    StaticMapBankFile = 0;
}
