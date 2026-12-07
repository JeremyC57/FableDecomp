// 00525d90 CThingManager::OnLevelUnload
// Leaf: ?OnLevelUnload@CThingManager@@QAEXJ_N@Z
// Flags:
// Retail 0x00525D90, 74 bytes, `ret 8`. vector<long>(1, level) expanded inline (malloc(4), no size test: n is the constant 1), the levels
//   vector passed to OnLevelsUnload 0x00525CD0, its storage freed inline.
// Port (agent DEF37, 2026-12-07, R35-1 debt): the row-local STLport model (allocator / _STLP_alloc_proxy / _Vector_base / vector, whose
//   allocate dropped the n != 0 test, so its _Vector_base<long>(n, a) copy read NEQ at 0x0050FA40) replaced by stlport/fable_containers.h;
//   the pick-any copies this TU emits (vector<long>(n, v, a) 0x00512630, _Vector_base<long>(n, a) 0x0050FA40, ~vector<long> 0x00CD2D0B)
//   are now EQ their owners. CThingManager stays the row-local declaration (engine/CThingManager.h declares neither OnLevelUnload nor
//   OnLevelsUnload; header request filed), as at HEAD.
#include "stlport/fable_containers.h"
class CThing;
class CThingManager {
private:void SaveThingsOnLevelReadyForUnloading(long,bool,std::vector<CThing*>&);
public:
    void OnLevelsUnload(const std::vector<long>& levels, bool saveThings);   // 0x00525CD0
    void OnLevelUnload(long level, bool saveThings);
};
// Analysis-only nonescaping callee context: its original level loop reads the vector.
// The callee is not a reconstruction target; tests substitute an observational fixture.
#pragma auto_inline(off)
__declspec(noinline) void CThingManager::OnLevelsUnload(const std::vector<long>&levels,bool saveThings){
 std::vector<CThing*>things;
 for(const long*p=levels.begin();p!=levels.end();++p)SaveThingsOnLevelReadyForUnloading(*p,saveThings,things);
}
#pragma auto_inline(on)
void CThingManager::OnLevelUnload(long level, bool saveThings)
{
    std::vector<long> levels(1, level);
    OnLevelsUnload(levels, saveThings);
}