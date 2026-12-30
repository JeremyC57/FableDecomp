// CGameScriptInterface::GetTimer(long timer) const -- the value of a script timer, 0 when there is none
// Leaf: ?GetTimer@CGameScriptInterface@@UBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7710, 46 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: find of the tree map<long, long> 0x006E7C40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CGameScriptInterface.h"

long CGameScriptInterface::GetTimer(long timer) const
{
    std::map<long, long>::const_iterator it = ScriptTimers.find(timer);
    if (it != ScriptTimers.end())
        return it->second;
    return 0;
}
