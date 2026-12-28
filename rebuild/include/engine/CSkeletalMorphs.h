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
#ifdef FABLE_RETAIL_CSKELETALMORPHS_ADD
    // Opt-in (row 0x0081B220): Ego_r.pdb / FableWin.pdb ?Add@CSkeletalMorphs@@QAEXKABVCEntry@1@@Z. Declaration only.
    void Add(unsigned long type, const CEntry& entry);                                              // 0x0081B220
#endif
private:
    CVectorMap<unsigned long, CEntry, CKeyPairCompareLess<unsigned long, CEntry> > Morphs;
#ifdef FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
    // Opt-in (row 0x004E6F0B CHeroMorphDef::operator=): the member-wise assignment expanded at the call, as FABLE_RETAIL_CVECTORMAP_ASSIGN
    // does for the map; left implicit, VC7.1 calls it out of line under optimize("s"), and Fable.exe has no such function.
public:
    FABLE_FORCEINLINE CSkeletalMorphs& operator=(const CSkeletalMorphs& other) { Morphs = other.Morphs; return *this; }
#endif
};
#ifdef FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN
// Opt-in (the sort of CTCHeroMorph::UpdateTextureMorphs 0x0071DE80, 0x0071EC60 .. 0x00721C10): Ego_r.pdb has the class, empty.
class CIsSkeletalMorphLowerPriorityThan {
public:
    bool operator()(const std::pair<CSkeletalMorphs::CEntry, float>& a, const std::pair<CSkeletalMorphs::CEntry, float>& b) const { return a.first.Priority < b.first.Priority; }
};
#endif
#endif
