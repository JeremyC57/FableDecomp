// CGameScriptInterface::WorldUpdate(bool active) -- once per game second, but never during a movie sequence or cutscene, count every script timer above zero down by one
// Leaf: ?WorldUpdate@CGameScriptInterface@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E75C0, 104 bytes (112 with int3 padding), thiscall, `ret 4`. Single caller 0x004A5D91.
// Identity: Ego_r.pdb name set `?WorldUpdate@CGameScriptInterface@@QAEX_N@Z`; `this` +0x3C is the ScriptTimers map<long, long> (Ego_r.pdb
//   offset 0x3C); the two virtual tests are IsInMovieSequence (slot 395, +0x62C) and IsInCutscene (slot 386, +0x608).
//   FableWin.pdb has the body in game_script_interface.cpp, lines 57-74.
// Callees: the two virtual slots, CWorld::GetFrame @ 0x0049D870, the map iterator's out-of-line operator++ @ 0x0059299D.
// Shape: the iterator is address-taken by the out-of-line ++ and lives in the dead `active` argument slot.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_SCRIPTTIMERS_MAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_map.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

// 0x0059299D is a size row (its copy from this unit would differ): called, not emitted here.
extern template std::_Rb_tree_iterator<std::pair<const long, long>, std::_Nonconst_traits<std::pair<const long, long> > >&
    std::_Rb_tree_iterator<std::pair<const long, long>, std::_Nonconst_traits<std::pair<const long, long> > >::operator++();

void CGameScriptInterface::WorldUpdate(bool active)
{
    if (active) {
        if (!IsInMovieSequence() && !IsInCutscene()) {
            if (CWorld::GetFrame() % CMainGameComponent::GetConstantFPS() == 0) {
                for (std::map<long, long>::iterator it = ScriptTimers.begin(); it != ScriptTimers.end(); ++it) {
                    if (it->second > 0)
                        --it->second;
                }
            }
        }
    }
}
