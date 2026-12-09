// CGameTimeManager::SetTimeAsStopped(bool stopped, long& handle) -- stopping hands out the next stop-time index (NextStopTimeIndex, post-incremented) through the reference and inserts it into StopTimeIndexes; un-stopping erases the index from the set
// Leaf: ?SetTimeAsStopped@CGameTimeManager@@QAEX_NAAJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BBE30, length 66 bytes, `ret 8`.
// Callees: set<long> tree insert_unique 0x00512DA0 (the pair<iterator,bool> result through a hidden pointer) and the tree's erase(const long&) 0x00639590.
// nfb21 (DEF69, D-DEF64-6): the made-up stand-ins CStopperSet_006bbe30 / SSetIterator_006bbe30 (Insert / Erase) replaced by std::set<long> on
//   stlport/fable_map.h. Ego_r.pdb CGameTimeManager: `set<long> StopTimeIndexes` at +44 and `long NextStopTimeIndex` after it (PDB +60; the retail
//   STLport set is 12 bytes, so +0x38). Self and bytes unchanged. The class is the shared engine/CGameTimeManager.h (FULL branch).
#define FABLE_RETAIL_STLP_SET                      // STLport set insert(const value_type&) / erase(const key_type&)
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY // the tree's erase(const key_type&) declared only (0x00639590)
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "stlport/fable_map.h"
#include "engine/CGameTimeManager.h"

void CGameTimeManager::SetTimeAsStopped(bool stopped, long& handle)
{
    if (stopped) {
        handle = NextStopTimeIndex++;
        StopTimeIndexes.insert(handle);
    } else {
        StopTimeIndexes.erase(handle);
    }
}
