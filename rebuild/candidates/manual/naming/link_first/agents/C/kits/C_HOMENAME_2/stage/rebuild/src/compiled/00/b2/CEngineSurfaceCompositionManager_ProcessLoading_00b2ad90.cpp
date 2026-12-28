// CEngineSurfaceCompositionManager::ProcessLoading(use_time_limit, end_time) -- the loading queues of the bank of finished surfaces and of the bank of custom textures
// Leaf: ?ProcessLoading@CEngineSurfaceCompositionManager@@QAEX_NN@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2AD90, 57 bytes, `ret 0Ch`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CResourceBank::ProcessLoadingQueue 0x009FC410, the base of each bank at +0x164.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_BANKS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_PROCESSLOADING
#include "fable_string.h"
#include "engine/CEngineSurfaceCompositionManager.h"

void CEngineSurfaceCompositionManager::ProcessLoading(bool use_time_limit, double end_time)
{
    CompletedBankFile.ProcessLoadingQueue(use_time_limit, end_time);
    CustomTextureBankFile.ProcessLoadingQueue(use_time_limit, end_time);
}
