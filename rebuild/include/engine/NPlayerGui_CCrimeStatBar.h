#ifndef FABLE_ENGINE_NPLAYERGUI_CCRIMESTATBAR_H
#define FABLE_ENGINE_NPLAYERGUI_CCRIMESTATBAR_H
#include "engine/NPlayerGui_CStatBar.h"
namespace NPlayerGui {
// Layout: original PDB CCrimeStatBar; native current fine+68, time left+6c.
class CCrimeStatBar:public CStatBar {
public:
#ifndef FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR
 CCrimeStatBar(const CPlayerGuiDef&); ~CCrimeStatBar();
#else
 // Opt-in (HP30, 2026-11-30, R523-1): no user-declared destructor, as FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR: retail ~CCrimeStatBar
 // 0x004431C0 is byte-identical to the implicit ~CStatBar 0x00443190 (FableWin ??1CCrimeStatBar@NPlayerGui@@QAE@XZ), and the retail
 // CCountedPointer<CCrimeStatBar>::DeleteData 0x00444DD0 inlines it. Needs FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR. No layout change.
 CCrimeStatBar(const CPlayerGuiDef&);
#endif
 virtual void DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo&,const CGraphicDataBank&,const C2DVector&,const C2DVector&,const CRGBColour&,unsigned char,bool);
 void SetFine(long); void SetNormalisedTimeLeft(float);
protected:
 virtual void DrawStatBox(const CEnginePrimitivePrepareInfo&,const CGraphicDataBank&,const C2DVector&,long,long,long,const CWideString&,unsigned char,bool,bool);
private:
 long CurrentFine;
 float NormalisedTimeLeft;
};
}
FABLE_STATIC_ASSERT_AT(18, sizeof(NPlayerGui::CCrimeStatBar)==112);
#endif
