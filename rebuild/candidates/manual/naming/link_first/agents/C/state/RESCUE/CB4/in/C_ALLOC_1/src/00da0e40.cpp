// CQ_MinionCampScript::GetRandomSpawnPoint(const std::list<CScriptThing>& points, CScriptThing& out) -- copy a uniformly chosen spawn point of the list into `out`; nothing happens for an empty list or once the script thread terminates
// Leaf: ?GetRandomSpawnPoint@CQ_MinionCampScript@NScript@@QAEXABV?$list@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@AAVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA0E40, length 141 bytes (padded to 144), `ret 8`.
// Callees: CScriptBase::IsActiveThreadTerminating @ 0x00CB7940 (x4), the list's out-of-line size() @ 0x00DA0ED0 (catalog
// label "CGuiControlTreePane::SortTreeRecursively" is propagated: the body counts the nodes from the header),
// rand @ 0x00BFEB16, CScriptThing::operator= @ 0x008AB980.
// Layout: STLport list = one header-node pointer; node {next +0, prev +4, CScriptThing data +8}.
// Shape: the index is `rand() % points.size()` (unsigned `div`; VC7.1 calls size() first); the walk counts i from 0 with
// end() re-read every pass; every exit re-tests the thread; the call after the loop keeps no test because both arms
// return.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
extern "C" int __cdecl rand();                     // 0x00BFEB16
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DECL
#include "stlport/fable_map.h"                     // list<CScriptThing>::size() const is out of line in this module (0x00DA0ED0)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_MinionCampScript : public CScriptBase {
public:
    void GetRandomSpawnPoint(const std::list<CScriptThing>& points, CScriptThing& out);
};
} // namespace NScript
using NScript::CQ_MinionCampScript;
void NScript::CQ_MinionCampScript::GetRandomSpawnPoint(const std::list<CScriptThing>& points, CScriptThing& out)
{
    if (points.empty())
        return;
    if (IsActiveThreadTerminating())
        return;
    unsigned int index = rand() % points.size();
    unsigned int i = 0;
    for (std::list<CScriptThing>::const_iterator it = points.begin(); it != points.end(); ++it, ++i) {
        if (IsActiveThreadTerminating())
            return;
        if (i == index) {
            if (IsActiveThreadTerminating())
                return;
            out = *it;
            return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
}
