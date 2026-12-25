#ifndef FABLE_ENGINE_NUISYSTEM_CNAVBUTTON_H
#define FABLE_ENGINE_NUISYSTEM_CNAVBUTTON_H
// NUISystem::CNavButton (new, chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent allocates it): RTTI .?AVCNavButton@NUISystem@@
// with the single direct base NUISystem::CClickable at +0 (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv) sit 0x30
// lower in retail (on the retail CClickable, sizeof 0x194), minus 4 after each STLport vector; constructor 0x00558B90 (retail
// `push 0x194 ; call operator new` in CreateComponent). Name set: Ego_r.pdb / FableWin.pdb ??0CNavButton@NUISystem@@QAE@J@Z.
// Only the constructor is declared (the factory row calls nothing else).
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
class CNavButton : public CClickable {
public:
#ifdef FABLE_RETAIL_CNAVBUTTON_COPY_CTOR
    CNavButton(const CNavButton&);                                          // 0x00558BC0, Ego_r.pdb / FableWin.pdb ??0CNavButton@NUISystem@@QAE@ABV01@@Z; declaration only (kit C_UITABLES_3)
#endif
    CNavButton(long);                                                       // 0x00558B90
#ifdef FABLE_RETAIL_CNAVBUTTON_VTABLE   // MC3 opt-in (owner 0x00558B90; thunks 0x00558D10 / 0x00558D20)
    virtual ~CNavButton() {}                       // Ego_r ??1CNavButton@NUISystem@@UAE@XZ, inline and empty (??_G 0x00558D30 stores the three vptrs, then ~CClickable)
    virtual void ChangeState(unsigned long state); // primary slot 48 = 0x00558C70, Ego_r ?ChangeState@CNavButton@NUISystem@@UAEXK@Z
#endif
};
}
FABLE_STATIC_ASSERT_AT(15, sizeof(NUISystem::CNavButton) == 0x194);
#endif
