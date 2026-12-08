// NPlayerGui::CStatBar::DrawStatBox (protected static __fastcall) -- draws a stat box: start or icon sprite, the stretched middle, the end or mirrored icon.
// Leaf: ?DrawStatBox@CStatBar@NPlayerGui@@KIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DVector@@JABVCWideString@@JE_N44@Z
// Grade: RELOCATION_MATCH (1174 bytes) -- B12B run 9, v/a6.cpp (body = a3; a5 dropped CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR, a6 placed the size
//   pragma above NPlayerGui_Graphics.h: every leaf-referenced and emitted pick-any copy EQ)
// Statement forms follow FableWin.pdb's DrawStatBox (0x02100D3B, /Od; module player_gui_draw_modules.obj; locals from its S_BPREL32
//   records): gui_def / graphic_bank / font, draw_pos copy, mirror flip, `C2DVector mid_pos;` before mid_width / text_width, the else-if
//   text growth, fudge and centre adjustments, two first-sprite branches (start_sprite / icon_sprite), icon_width initialised to 0,
//   mid_height, mid_coord_x, end_width, middle_box(C2DVector, C2DExtentsF), GFToScreen on every sprite position, GetTRPos for end_pos.
// Constants: retail reads dword constants (33, 37, 6, 16, 0.5 at 0x0125A2A8 / 0x0125A2A4 / 0x0125A2A0 / 0x01238164 / 0x0122F59C); FableWin's
//   /Od operands are qword, but double literals give qword operands under VC7.1 too (a1, DIFFER(1187v1174)), so the literals are float.
// Pragmas: retail's biased frame (lea ebp,[esp-58h] ; sub esp,0ECh) is the TU's optimize("s", on) under /O2 /Oy; adding optimize("y", off)
//   gives a plain ebp frame (a1); /O1 /Oy- without pragmas DIFFER(1181v1174) (a4). The pragma sits after C2DBoxF.h and the sprite header
//   (EXTRA_RULES 2026-11-20 clause: their opt-in blocks end with optimize("", on)) and before NPlayerGui_Graphics.h, so the inline
//   GFToScreen copy 0x00643BE2 comes out as retail's size copy. The position-sprite ctor 0x00493AC2 is declared only (no CRIME_CTOR body),
//   so no /O2 copy of that size-built COMDAT is emitted.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00645853, 1174 bytes, protected static __fastcall (info ecx, handles edx), `ret 20h`.
// Identity (two sources): FableWin.pdb 0x02100D3B and Ego_r.pdb 0x00688240 ?DrawStatBox@CStatBar@NPlayerGui@@KIX.. (protected static); the
//   landed callers bind it as ...SIX over CRetailVector, see NAME_FIXES.tsv. Declared by the hdr opt-in FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAWSTATBOX.
// Callees: CPlayerGui::PeekGuiDef 0x00438570, CDisplayManager::GetRenderTargetDimensions 0x009BEDC0, CFontBank::GetStringWidth 0x0048DA62,
//   CEnginePrimitive2DSprite ctors 0x00493AC2 (position) / 0x0041BEB0 (box), _ftol 0x00BFEA70 (ScaleAlpha), CGraphicDataBank
//   GetGraphicMaxWidth / Height (virtual +0x5C / +0x60), CIEngine::SetPersistentPrimitive (virtual +0x5C).
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_C2DBOXF_CORNERPOS
#define FABLE_RETAIL_C2DEXTENTSF
#define FABLE_RETAIL_CDISPLAYMANAGER_RENDERTARGET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FORCEINLINE_RELEASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_FORCEINLINE_CLEAR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_CTOR_BODY
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_BOX_OWNER_SPEED_PASS26
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CIENGINE_CONVERTSCREENPOS
#define FABLE_RETAIL_CIENGINE_CONVERTWORLDPOS
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_GRAPHICBANK
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUI_PEEKFONTBANK
#define FABLE_RETAIL_C2DBOXF_GETTRPOS_PASS30
#define FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAWSTATBOX
#define FABLE_RETAIL_CFONTBANK_STRING_HELPERS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CFontBank.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#pragma optimize("s", on)   // the statbar TU size pragma: after C2DBoxF.h / CEnginePrimitive2DSprite.h (their opt-in blocks end with optimize("", on)), before NPlayerGui_Graphics.h
#include "engine/NPlayerGui_Graphics.h"
#include "engine/NPlayerGui_CStatBar.h"

extern CDisplayManager* GPDisplayManager;                                // 0x013B8390 ?GPDisplayManager@@3PAVCDisplayManager@@A

void NPlayerGui::CStatBar::DrawStatBox(const CEnginePrimitivePrepareInfo& info,std::vector<CEnginePrimitiveHandle>& handles,const C2DVector& tl_pos,
 long icon_graphic,const CWideString& stat_text,long border_graphic,unsigned char alpha,bool mirror,bool centre,bool fudge)
{
 const CPlayerGuiDef& gui_def=CPlayerGui::PeekGuiDef();
 const CGraphicDataBank& graphic_bank=CPlayerGui::Get().PeekGraphicBank();
 const CFontBank& font=CPlayerGui::Get().PeekFontBank();
 C2DVector draw_pos(tl_pos);
 if(mirror) draw_pos.X=GPDisplayManager->GetRenderTargetDimensions().X-draw_pos.X;
 C2DVector mid_pos;
 float mid_width=gui_def.StatBoxMaxWidth;
 float text_width=font.GetStringWidth(stat_text);
 if(!mirror && text_width>33.0f) mid_width+=text_width-33.0f;
 else if(mirror && fudge) mid_width+=text_width-37.0f;
 if(mirror && fudge) draw_pos.X-=graphic_bank.GetGraphicMaxWidth(gui_def.StatBoxStartGraphic)+mid_width+6.0f;
 if(centre) draw_pos.X=(GPDisplayManager->GetRenderTargetDimensions().X-16.0f-mid_width)/2.0f;
 if(mirror || icon_graphic==0) {
  draw_pos+=gui_def.StatBoxLeftOffset;
  mid_pos=draw_pos;
  CEnginePrimitive2DSprite start_sprite(0,GFToScreen(draw_pos),ENGINE_2D_LAYER_3,gui_def.StatBoxStartGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,
   ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,CPlayerGui::Get().ScaleAlpha(alpha),255,255,255,2,C2DVector(0,0),C2DVector(0,0));
  info.Engine.SetPersistentPrimitive(handles[0],start_sprite,0xc0);
 } else {
  mid_pos=draw_pos;
  mid_pos+=gui_def.StatBoxLeftOffset;
  CEnginePrimitive2DSprite icon_sprite(0,GFToScreen(draw_pos),ENGINE_2D_LAYER_2,icon_graphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,
   ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,CPlayerGui::Get().ScaleAlpha(alpha),255,255,255,2,C2DVector(0,0),C2DVector(0,0));
  info.Engine.SetPersistentPrimitive(handles[0],icon_sprite,0xc0);
 }
 float icon_width=0;
 if(icon_graphic>0) icon_width=graphic_bank.GetGraphicMaxWidth(icon_graphic);
 else icon_width=graphic_bank.GetGraphicMaxWidth(gui_def.StatBoxStartGraphic);
 float mid_height=graphic_bank.GetGraphicMaxHeight(gui_def.StatBoxMiddleGraphic);
 float mid_coord_x=mid_pos.X+icon_width/2.0f;
 if(icon_graphic==0) mid_coord_x+=icon_width/2.0f;
 float end_width=graphic_bank.GetGraphicMaxWidth(gui_def.StatBoxEndGraphic);
 C2DBoxF middle_box(C2DVector(mid_coord_x,mid_pos.Y),C2DExtentsF(mid_width-end_width,mid_height));
 CEnginePrimitive2DSprite middle_sprite(0,GFToScreen(middle_box),ENGINE_2D_LAYER_3,gui_def.StatBoxMiddleGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,
  ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,CPlayerGui::Get().ScaleAlpha(alpha),255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[1],middle_sprite,0xc0);
 if(mirror && icon_graphic>0) {
  C2DVector end_pos=middle_box.GetTRPos()+gui_def.StatBoxRightOffset;
  CEnginePrimitive2DSprite icon_sprite(0,GFToScreen(end_pos),ENGINE_2D_LAYER_2,icon_graphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,
   ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,CPlayerGui::Get().ScaleAlpha(alpha),255,255,255,2,C2DVector(0,0),C2DVector(0,0));
  info.Engine.SetPersistentPrimitive(handles[2],icon_sprite,0xc0);
 } else {
  C2DVector end_pos=middle_box.GetTRPos();
  CEnginePrimitive2DSprite end_sprite(0,GFToScreen(end_pos),ENGINE_2D_LAYER_3,gui_def.StatBoxEndGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,
   ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,CPlayerGui::Get().ScaleAlpha(alpha),255,255,255,2,C2DVector(0,0),C2DVector(0,0));
  info.Engine.SetPersistentPrimitive(handles[2],end_sprite,0xc0);
 }
}