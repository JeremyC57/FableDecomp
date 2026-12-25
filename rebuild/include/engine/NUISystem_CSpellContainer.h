#ifndef FABLE_ENGINE_NUISYSTEM_CSPELLCONTAINER_H
#define FABLE_ENGINE_NUISYSTEM_CSPELLCONTAINER_H
#ifdef FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
#ifndef FABLE_RETAIL_CSPELLCONTAINER_VSLOTS
#define FABLE_RETAIL_CSPELLCONTAINER_VSLOTS
#endif
#ifndef FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#endif
#endif
// NUISystem::CSpellContainer (new, chunk 765): RTTI .?AVCSpellContainer@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124786C (+0, slot 0 the ??_G 0x005460A0), 0x01247848 (+4, CObserver) and 0x01247840 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CSpellContainer@NUISystem@@QAE@J@Z, ??0CSpellContainer@NUISystem@@QAE@ABV01@@Z, ??1CSpellContainer@NUISystem@@UAE@XZ.
// The destructor 0x00545840 removes the observer from CManager, then the compiler destroys the BaseSpells vector.
// Data members are not modelled (no row needs them), hence no sizeof assertion. The overrides come with an opt-in below.
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#endif
namespace NUISystem {
class CSpellContainer : public CChangingStateComponent {
public:
    CSpellContainer(long);
    CSpellContainer(const CSpellContainer&);
    virtual ~CSpellContainer();
#ifdef FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the table 0x0124786C differs from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Initialise();                                          //  43 0x00545E60
#endif
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CSPELLCONTAINER_VSLOTS
// agentFAM04 (2026-11-11): retail CComponent override missing here (vtable 0x0124786C slot 64, Ego_r / FableWin ?RemoveChild@CSpellContainer@NUISystem@@UAEXK@Z). Declaration only.
    virtual void RemoveChild(unsigned long);                        // slot 64, 0x00545610
#endif // FABLE_RETAIL_CSPELLCONTAINER_VSLOTS
#ifdef FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
    // Retail opt-in (chunk 800, row 0x00544D20 CSpellContainerList::ProcessEvent): the new virtuals of the primary vtable
    // 0x0124786C (rebuild/manifest/rtti-vtables.tsv slots 142..148), names Ego_r.pdb / FableWin.pdb ?..@CSpellContainer@NUISystem@@
    // (AddChildDynamically UAEXAAV?$CCountedPointer..@K@Z, AssignSpell UAEJ..K@Z, UnAssignSpell UAEXK@Z, SetEmptySlotDef UAEXK@Z,
    // AcceptAssignments UAEXXZ, AddChildAndSetOffsets UAEXAAV?$CCountedPointer..@Z, GetBaseSpells UAEAAV?$vector..XZ); slot 145 is the
    // only remaining void(unsigned long) name (its body stores EmptySlot +0x170). Declarations only.
    virtual void AddChildDynamically(CCountedPointer<CComponent>&, unsigned long);               // slot 142 0x00545F00
    virtual long AssignSpell(CCountedPointer<CComponent>&, unsigned long);                       // slot 143 0x005458A0
    virtual void UnAssignSpell(unsigned long);                                                    // slot 144 0x00545B10
    virtual void SetEmptySlotDef(unsigned long);                                                  // slot 145 0x00546060
    virtual void AcceptAssignments();                                                             // slot 146 0x00545670
    virtual void AddChildAndSetOffsets(CCountedPointer<CComponent>&);                            // slot 147 0x00545DF0
    virtual std::vector<CCountedPointer<CComponent> >& GetBaseSpells();                          // slot 148 0x00546070
#endif
#ifdef FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x17c ; call operator new` before the
    // constructor 0x00545720): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x17c. Members only: no row reads them yet.
protected:
    std::vector<CCountedPointer<CComponent> > BaseSpells; // +0x15c (STLport 12 bytes; Ego_r +396)
    std::pair<CComponent*,unsigned long> NewSpell; // +0x168 (Ego_r +412)
    long EmptySlot;                              // +0x170 (Ego_r +420; SetEmptySlotDef stores it)
    C2DVector PositionOffset;                    // +0x174 (Ego_r +424)
#endif
};
}
#ifdef FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
FABLE_STATIC_ASSERT_AT(52, sizeof(NUISystem::CSpellContainer) == 0x17c);
#endif
#endif
