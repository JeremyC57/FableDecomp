#ifndef FABLE_ENGINE_NUISYSTEM_CSCROLLINGCOMPONENT_H
#define FABLE_ENGINE_NUISYSTEM_CSCROLLINGCOMPONENT_H
// NUISystem::CScrollingComponent (new, chunk 765): RTTI .?AVCScrollingComponent@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x012482CC (+0, slot 0 the ??_G 0x00547260), 0x012482A8 (+4, CObserver) and 0x012482A0 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CScrollingComponent@NUISystem@@QAE@J@Z, ??0CScrollingComponent@NUISystem@@QAE@ABV01@@Z, ??1CScrollingComponent@NUISystem@@UAE@XZ.
// The constructor 0x00546F40 is the base call and the three vptrs; the ??_G 0x00547260 inlines an empty destructor.
// Data members are not modelled (no row needs them), hence no sizeof assertion. The overrides come with an opt-in below.
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
class CScrollingComponent : public CChangingStateComponent {
public:
    CScrollingComponent(long);
    CScrollingComponent(const CScrollingComponent&);
    virtual ~CScrollingComponent();
#ifdef FABLE_RETAIL_CSCROLLINGCOMPONENT_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the table 0x012482CC differs from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change.
    virtual void Update(float);                                         //   1 0x00546FC0
    virtual void UpdatePosition(float);                                 //  34 0x00547050
    virtual void Initialise();                                          //  43 0x00547160
    virtual void ChangeState(unsigned long);                            //  48 0x00547010
#endif
};
}
#endif
