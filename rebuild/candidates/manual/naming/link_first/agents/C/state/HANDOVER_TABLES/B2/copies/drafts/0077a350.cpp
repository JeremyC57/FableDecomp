// CTCDExperienceOrb::GetExperienceOrbsToCreateForTotalExperience(long totalExperience, vector<long>& orbs) const -- split an experience total into orb values: repeatedly take the def's experience threshold just below the remaining total (lower_bound, stepped back unless at the first), at least 1, append it and subtract it until nothing remains
// Leaf: ?GetExperienceOrbsToCreateForTotalExperience@CTCDExperienceOrb@@ABEXJAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Naming wave 26 (family vlong): std::vector takes STLport's allocator<_Tp> parameter and its grow-insert 0x00440990 is the protected
//   ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the own
//   row's spelling, c689 queue). Was the public vector<long> member without the allocator.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077A350, 223 bytes (+1 int3), `ret 8`.
// Name: FableWin.pdb `?GetExperienceOrbsToCreateForTotalExperience@CTCDExperienceOrb@@ABEXJAAV?$vector@JV?$allocator@J@std@@@std@@@Z`
//   (private const); the one caller is CTCDExperienceOrb::Create(CThing&) 0x0077A890. Label correction: catalog
//   "SortedMap_FillFromSortedTree" -> CTCDExperienceOrb::GetExperienceOrbsToCreateForTotalExperience.
// Callees: vector<long>::_M_insert_overflow(pos, const long&, const __true_type&, 1, true) 0x00440990 (the landed
//   0x00BBAC20 push_back model).
// Layout: CTCDExperienceOrb PDef +0x0c (the landed CombineWithExperienceOrb model); CExperienceDef::
//   ParticleScalesPerExperiencePoints +0x2c (Ego_r.pdb, map<long, float>: the thresholds are its keys).
// Shape: `while (total > 0)` over the parameter (kept in ebx, its slot then homes the `1L` temporary of STLport's
//   `max(it->first, 1L)` and the push_back's empty tag); the map's lower_bound and the const_iterator `--` (STLport
//   `_Rb_global<bool>::_M_decrement`) are inlined; the orb value is a named local homed in the dead `orbs` slot.
// The one push_back calls vector<long>::_M_insert_overflow 0x00440990 with its STLport body in sight (no inline control needed).
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // 0x00485FF3
#define FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29            // map::lower_bound const
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE              // the _tree.h lower_bound wrappers ..
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22            // .. with their walks in sight
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY       // 0x004294E2
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

class CExperienceDef {
public:
    unsigned char _pad_0x00[0x28];
    long OrbCombiningParticleEffect;                                  // +0x28
    std::map<long, float> ParticleScalesPerExperiencePoints;          // +0x2c
};

template<class T> class CDefPointer {
public:
    T* Object;
    T* operator->() const { return Object; }
};

class CThing;

class CTCDExperienceOrb {
public:
    void* __vftable;                                      // +0x00 (CTCBase)
    CThing* ParentThing;                                  // +0x04
    bool ToBeRemoved;                                     // +0x08
    bool IsInGlobalUpdateTCs;                             // +0x09
    CDefPointer<CExperienceDef> PDef;                     // +0x0c
    long ExperiencePoints;                                // +0x10
private:
    const CExperienceDef& GetDef() const { return *PDef.Object; }
    void GetExperienceOrbsToCreateForTotalExperience(long totalExperience, std::vector<long>& orbs) const;
};

void CTCDExperienceOrb::GetExperienceOrbsToCreateForTotalExperience(long totalExperience, std::vector<long>& orbs) const
{
    while (totalExperience > 0) {
        std::map<long, float>::const_iterator it = GetDef().ParticleScalesPerExperiencePoints.lower_bound(totalExperience);
        if (it != GetDef().ParticleScalesPerExperiencePoints.begin())
            --it;
        long orbExperience = (std::max)(it->first, 1L);
        orbs.push_back(orbExperience);
        totalExperience -= orbExperience;
    }
}