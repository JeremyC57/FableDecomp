// C3DAnimationStats::GetAllEventNames(std::vector<CCharString>& names) const -- reserve one slot per timing event and append every event's name (the TimingEvents multimap keys) through a back inserter
// Leaf: ?GetAllEventNames@C3DAnimationStats@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4EF90, 42 bytes, `ret 4`. Name: Ego_r.pdb / FableWin.pdb
//   ?GetAllEventNames@C3DAnimationStats@@QBEXAAV?$vector@VCCharString@@...; the landed caller
//   NAnimationEvents::CManager::GetEmbeddedEventsBetweenTimes 0x006F9820 (and 0x006F9240) passes a C3DAnimationStats and
// Callees: vector<CCharString>::reserve 0x004BA7A0, for_each 0x00A557E0.
// CFillTimingEventNames: Ego_r.pdb and FableWin.pdb (one member, Names). FableWin.exe 0x032239C0 calls std::for_each with it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DANIMATIONSTATS_GETALLEVENTNAMES
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "engine/C3DAnimationStats.h"

class CFillTimingEventNames {
public:
    CFillTimingEventNames(std::vector<CCharString>& names) : Names(names) { }
    void operator()(const std::pair<const CCharString, float>& event) const { Names.push_back(event.first); }
private:
    std::vector<CCharString>& Names;
};

void C3DAnimationStats::GetAllEventNames(std::vector<CCharString>& names) const
{
    names.reserve(TimingEvents.size());
    std::for_each(TimingEvents.begin(), TimingEvents.end(), CFillTimingEventNames(names));
}
