// Leaf: ?GetBoneLODs@CLODStateBlock@CMeshBankStateBlock@@QAEXAAV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@J@Z
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK_BONE_LODS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "engine/CMeshBankStateBlock.h"

void CMeshBankStateBlock::CLODStateBlock::GetBoneLODs(std::set<CCharString>& bones, long lod)
{
    bones.clear();
    for (std::map<CCharString, long>::iterator it = BoneLODs.begin(); it != BoneLODs.end(); ++it)
        if (it->second == lod)
            bones.insert(it->first);
}