#ifndef FABLE_ENGINE_NPLAYERGUI_CSTATBAR_H
#define FABLE_ENGINE_NPLAYERGUI_CSTATBAR_H
#include "engine/NPlayerGui_CStatBase.h"
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "fable_string.h"
#endif
class CFontBank; class CWideString;
namespace NPlayerGui {
// Layout: both PDBs; base72, six scalar words, FontBank+96, STLport list+100.
class CStatBar:public CStatBase {
public:
 unsigned long GraphicFrame,OldGraphicFrame;
 long GraphicIndex,BorderGraphicIndex,EffectIndex,OldEffectIndex;
 const CFontBank& FontBank;
 CStatBar(const CPlayerGuiDef&); CStatBar(const CStatBar&);
#ifndef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
 ~CStatBar();
#endif
 virtual void DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo&,const CGraphicDataBank&,const C2DVector&,const C2DVector&,const CRGBColour&,unsigned char,bool);
 virtual void ClearPrimitiveHandles();
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXTS
 // hand3c opt-in (row 0x00439BB0 CPlayerGui::UpdateMoney): Ego_r.pdb / FableWin.pdb ?UpdateChangeTexts@CStatBar@NPlayerGui@@QAEXXZ
 // (out of line in retail at 0x00646B12) and ?AddChangeText@CStatBar@NPlayerGui@@QAEXABVCRGBColour@@ABVCWideString@@J_N@Z (0x0064DAE0).
 // Declarations only: no layout change.
 void UpdateChangeTexts();                                            // 0x00646B12
 void AddChangeText(const CRGBColour& colour,const CWideString& text,long value,bool start_to_end);   // 0x0064DAE0
#endif
protected:
 virtual void DrawStatBox(const CEnginePrimitivePrepareInfo&,const CGraphicDataBank&,const C2DVector&,long,long,long,const CWideString&,unsigned char,bool,bool);
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAWSTATBOX
 // Retail opt-in (row 0x00645853): FableWin.pdb 0x02100D3B ?DrawStatBox@CStatBar@NPlayerGui@@KIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@
 // VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z (protected static
 // __fastcall, `ret 20h`; parameter names from its S_BPREL32 records). Declaration only: no layout change.
 static void FABLE_FASTCALL DrawStatBox(const CEnginePrimitivePrepareInfo& info,std::vector<CEnginePrimitiveHandle>& handles,const C2DVector& tl_pos,
  long icon_graphic,const CWideString& stat_text,long border_graphic,unsigned char alpha,bool mirror,bool centre,bool fudge);   // 0x00645853
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_DRAWCHANGETEXT
 // Opt-in (hand3c2, row 0x00646762 CStatBar::DrawStatBarOnLeft): Ego_r.pdb / Ego_d.pdb ?DrawChangeText@CStatBar@NPlayerGui@@IAEXABVC2DVector@@ABVCWideString@@ABVCRGBColour@@@Z
 // (protected; out of line in retail at 0x00645F2E, landed). Declaration only.
 void DrawChangeText(const C2DVector&,const CWideString&,const CRGBColour&);                    // 0x00645F2E
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
 // NFB8 opt-in (run statbar, rows 0x00645CE9 / 0x00646A46 / 0x007E5680 / 0x005EA400): the two static __fastcall box drawers, out of line in
 // retail. Ego_r.pdb + FableWin.pdb (0x02100BC5) ?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@
 // VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N@Z (public, 0x00646A46, `ret 18h`)
 // and Ego_r.pdb + FableWin.pdb (0x02100D3B) ?DrawStatBox@CStatBar@NPlayerGui@@KIX...JE_N44@Z (protected, 0x00645853, the overload of the
 // virtual above). Declarations only: no layout change. The block ends protected, as the members below it are.
public:
 static void FABLE_FASTCALL DrawStatBoxWithText(const CEnginePrimitivePrepareInfo&,std::vector<CEnginePrimitiveHandle>&,const C2DVector&,long,const CWideString&,long,unsigned char,bool);   // 0x00646A46
protected:
 static void FABLE_FASTCALL DrawStatBox(const CEnginePrimitivePrepareInfo&,std::vector<CEnginePrimitiveHandle>&,const C2DVector&,long,const CWideString&,long,unsigned char,bool,bool,bool);   // 0x00645853
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
 // Both original nested class records; native size36, needed for normal list lifetimes.
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
public:   // for the instantiation of its list members (row 0x006567EC)
#endif
 class CChangeText {public:
  C2DVector OldOffset,Offset;
  CWideString Text;
  long Value;
  CRGBColour Colour;
  bool StartToEnd;
  float PercentageThrough;
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
  // Opt-in (rows 0x0064DAE0 / 0x006567EC): the landed constructors 0x00654F80 and 0x0065564B. Declarations only.
  CChangeText(const C2DVector& offset,const CRGBColour& colour,const CWideString& text,long value,bool startToEnd);
  CChangeText(const CChangeText& other);
#endif
 };
#ifdef FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
protected:
#endif
#else
 class CChangeText;
#endif
 std::list<CChangeText> ChangeTexts;
};
}
FABLE_STATIC_ASSERT_AT(21, sizeof(NPlayerGui::CStatBar)==104);
#endif
