#ifndef FABLE_ENGINE_CSKELETALMORPHS_H
#define FABLE_ENGINE_CSKELETALMORPHS_H
// The class as engine/CTCHeroMorph.h had it (layout and names: Ego_r.pdb), in a header of its own for the sort instances of its map
// (0x0081E0F0 and its callees). Needs FABLE_RETAIL_CCHARSTRING and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CDefString.h"
class CSkeletalMorphs {
public:
    class CEntry {
    public:
        CDefString MorphName;                           // +0x00
        short Priority;                                 // +0x04
        bool SupressesLowerMorphs;                      // +0x06 (PDB spelling)
    };
    bool GetAllMorphsOfType(unsigned long type, std::vector<CEntry>& entries) const;                // 0x0081AE50
private:
    CVectorMap<unsigned long, CEntry, CKeyPairCompareLess<unsigned long, CEntry> > Morphs;
};
#endif
