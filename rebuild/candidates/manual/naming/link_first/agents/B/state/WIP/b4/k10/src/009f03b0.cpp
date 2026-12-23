// CCodeSectionManager::DeregisterSection(CCharString short_name) -- drop a registered code section: unload it if loaded, erase its short
// name, and for a real handle erase its long name and its descriptor.
// Flags: /O2 /Oy /W3 
// Leaf: ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z
// Naming (agent DEF73 run dereg, 2026-12-09): was ?RemoveSection@CCodeSectionManager@CodeSections@@QAEXVCCharString@@@Z (a descriptive name in
//   a made-up namespace). Ego_r.pdb + FableWin.pdb: ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z, the void(CCharString) member
//   whose name fits (class at global scope; the others are the Load / UnloadSectionLongName wrappers); the body erases the name from ShortNameToHandle, LongNameToHandle and
//   SectionDesc, and ~CScriptInfoManager 0x00CB5B90 calls it for every section name it registered. GetSection is the PDB private
//   ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z (0x009F0240); its `name` / `active` are LongName +4 / Loaded +8.
// Pick-any: ??MCCharString@@QBE_NABV0@@Z, 39 bytes, not called by this row; the same copy as in 0x009A80B0.

#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "engine/CCodeSectionManager.h"

void CCodeSectionManager::DeregisterSection(CCharString short_name)
{
    std::map<CCharString, unsigned long>::iterator it = ShortNameToHandle.find(short_name);
    if (it != ShortNameToHandle.end()) {
        unsigned long handle = it->second;
        if (GetSectionDesc(handle).Loaded && handle != ~0UL && GetSectionDesc(handle).Loaded)
            GetSectionDesc(handle).Loaded = false;
        ShortNameToHandle.erase(it);
        if (handle > 0) {
            CCharString long_name(GetSectionDesc(handle).LongName);
            std::map<CCharString, unsigned long>::iterator long_it = LongNameToHandle.find(long_name);
            if (long_it != LongNameToHandle.end())
                LongNameToHandle.erase(long_it);
            std::map<unsigned long, CSectionDesc>::iterator desc = SectionDesc.find(handle);
            if (desc != SectionDesc.end())
                SectionDesc.erase(desc);
        }
    }
}
