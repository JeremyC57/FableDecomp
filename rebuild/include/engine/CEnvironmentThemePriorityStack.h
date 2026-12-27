#ifndef FABLE_CENVIRONMENTTHEMEPRIORITYSTACK_H
#define FABLE_CENVIRONMENTTHEMEPRIORITYSTACK_H
// New header (chunk 1021, row 0x006B3E60 CEnvironment::SetWeightedThemes). Ego_r.pdb NEnvironmentInternal::CEnvironmentThemePriorityStack
// (struct_layouts_egor.tsv: 16 bytes in the donor, one member `CArray<CEnvironmentThemePriorityStackEntry> Ents`; 12 bytes in retail,
// the STLport vector). FableWin.pdb ?GetEntry@CEnvironmentThemePriorityStack@NEnvironmentInternal@@QAEAAVCEnvironmentThemePriorityStackEntry@2@J@Z
// is inline (no Ego_r.pdb copy; 0x006B3F66..0x006B3F81 expands it). The out-of-line members (ProcessTransitions 0x00887B00,
// CalculateTheme 0x008889C0, ctor 0x008883C0) are landed with local models; declarations only here.
#include "engine/CArray.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
namespace NEnvironmentInternal {
class CEnvironmentThemePriorityStack {
    CArray<CEnvironmentThemePriorityStackEntry> Ents;
public:
#ifdef FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_CTOR
    // Opt-in (row 0x006B4900): the constructor of both PDBs, ??0CEnvironmentThemePriorityStack@NEnvironmentInternal@@QAE@J@Z. Declaration only.
    CEnvironmentThemePriorityStack(long count);                                                     // 0x008883C0
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_COPY_DECL
    // Opt-in (row 0x006B7290 push_back of the vector of stacks): the copy constructor, called out of line in retail. Declaration only.
    CEnvironmentThemePriorityStack(const CEnvironmentThemePriorityStack& other);                    // 0x006B6840
#endif
    CEnvironmentThemePriorityStackEntry& GetEntry(long index) { return Ents[index]; }
    void ProcessTransitions();
    void CalculateTheme(CBlendedEnvironmentTheme&,float,const CEnvironmentThemeResourcePallette&);
};
}
#endif
