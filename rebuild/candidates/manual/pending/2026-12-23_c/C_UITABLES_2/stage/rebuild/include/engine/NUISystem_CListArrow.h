#ifndef FABLE_ENGINE_NUISYSTEM_CLISTARROW_H
#define FABLE_ENGINE_NUISYSTEM_CLISTARROW_H
#ifdef FABLE_RETAIL_CLISTARROW_OVERRIDES
#ifndef FABLE_RETAIL_CLISTARROW_VSLOTS
#define FABLE_RETAIL_CLISTARROW_VSLOTS
#endif
#endif
// NUISystem::CListArrow (new, chunk 765): RTTI .?AVCListArrow@NUISystem@@, single direct base NUISystem::CSprite at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x01248F94 (+0, slot 0 the ??_G 0x0054C360), 0x01248F6C (+4, CObserver) and 0x01248F64 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CListArrow@NUISystem@@QAE@J@Z, ??0CListArrow@NUISystem@@QAE@ABV01@@Z, ??1CListArrow@NUISystem@@UAE@XZ.
// The constructor 0x0054C1D0 is CSprite(long) 0x0041B800 and the three vptrs; no own members (CManager::CreateComponent news
// the CSprite size).
// Data members are not modelled (no row needs them), hence no sizeof assertion. The overrides come with an opt-in below.
#include "engine/NUISystem_CSprite.h"
namespace NUISystem {
class CListArrow : public CSprite {
public:
    CListArrow(long);
    CListArrow(const CListArrow&);
    virtual ~CListArrow();
#ifdef FABLE_RETAIL_CLISTARROW_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the table 0x01248F94 differs from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Update(float);                                         //   1 0x0054C2A0
    virtual void Initialise();                                          //  43 0x0054C250
    virtual void ChangeState(unsigned long);                            //  48 0x0054C270
#endif
#ifdef FABLE_RETAIL_CLISTARROW_VSLOTS
// agentFAM04 (2026-11-11): retail virtuals of vtable 0x01248F94 the declarations above lack (Ego_r / FableWin
// ?SetMinToDraw@CListArrow@NUISystem@@UAEXJ@Z / ?SetMaxToDraw@CListArrow@NUISystem@@UAEXJ@Z, slots 149 / 150). Declarations only.
public:
    virtual void SetMinToDraw(long);                                // slot 149, 0x0054C320
    virtual void SetMaxToDraw(long);                                // slot 150, 0x0054C330
#endif // FABLE_RETAIL_CLISTARROW_VSLOTS
#ifdef FABLE_RETAIL_CLISTARROW_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x190 ; call operator new` before the
    // constructor 0x0054C1D0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x190. Members only: no row reads them yet.
protected:
    long MinToDraw;                              // +0x184 (Ego_r +436)
    long MaxToDraw;                              // +0x188
    bool Internal;                               // +0x18c
#endif
};
}
#ifdef FABLE_RETAIL_CLISTARROW_MEMBERS
FABLE_STATIC_ASSERT_AT(35, sizeof(NUISystem::CListArrow) == 0x190);
#endif
#endif
