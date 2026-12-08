#pragma optimize("s",on)
// CSubtitleRenderer::DrawBox(info, handles, original_text_box, layer) -- draws the subtitle text box as nine sprites (four corners, four edges, the back) from the player GUI def's TextBox graphics around the text box grown by 1.25% of the render-target width.
// Grade: RELOCATION_MATCH (1772 bytes) -- B12B run 8, v/r28.cpp (body = v/r23.cpp; r28 only places the pragmas for the pick-any copies)
// Statement forms follow FableWin.pdb's DrawBox (0x01A652F6, /Od): text_box copy + four member offsets, GetWidth, GetHeight, GetTLPos into
//   the named tl_pos; the TR / ML / back positions as tl_pos + C2DVector(..) (??HC2DVector); ML reads tl_height, bl_height, ml_width before
//   ml_height / ml_pos; mr_coord_x and bm_coord_y named locals (FableWin S_BPREL32 -0x160 / -0x1E8); MR guarded by ml_height (FableWin
//   fld [ebp-1DCh] at 0x01A65A26); bl_pos.Y = tl_pos.Y + tl_height + ml_height; br_pos built inline from tl_pos, extents and BR sizes.
// Bracket: `(text_box.GetWidth())` and `(text_box.GetHeight())` are byte-required together: they give retail's TLY store/re-read
//   (fstp [ebp+3Ch] 0x0048E108, fsub [ebp+3Ch] 0x0048E131) and the text_box slot at [ebp+38h] (0x0048E0CA). Measured: GetHeight alone
//   DIFFER(1772v1772) h2; the offset product bracketed instead h30; no natural placement found, so the wrap form (precedent GOTCHAS wf2,
//   a bracketed inlined float call on the right of an assignment).
// Bracket: `text_box_width-(tl_width*2.0f)` / `text_box_height-(tl_height*2.0f)` in the back extents are byte-required (without them the
//   push / x87 interleave at 0x0048E6F6..0x0048E71E differs, h38); `2.0f*x` and a bracketed operator+ fail (h38).
// Pick-any copies (all four leaf-referenced COMDATs EQ, pickany_vs_retail.py): the box-sprite ctor 0x0041BEB0 is an /O2 copy, given its
//   owner profile by CEnginePrimitive2DSprite.h BOX_OWNER_SPEED_PASS26 (scaffolding; ends with optimize("", on)); the size pragma opens the
//   row (the in-class position ctor 0x00493AC2 is a size copy) and is re-issued right after that header. Object v r23 (row-head pragma
//   only): only the box-sprite ctor COMDAT differs (149 -> 171 bytes, now EQ); C2DBoxF 0x004371A0 / 0x0041A7E0 EQ either way.
// Leaf: ?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048E0A2, 1772 bytes, __fastcall `ret 8`, biased frame (lea ebp,[esp-70h] ; sub esp,2C4h): the
//   subtitle_renderer TU's #pragma optimize("s", on) (as the landed DrawButtonGraphics 0x0048E78E).
// Identity (two sources): FableWin.pdb 0x01A652F6 and Ego_r.pdb 0x0049713F ?DrawBox@CSubtitleRenderer@@SIX..; engine/CSubtitleRenderer.h declares it.
// Callees: CPlayerGui::PeekGuiDef 0x00438570, CDisplayManager::GetRenderTargetDimensions 0x009BEDC0, CEnginePrimitive2DSprite ctors
//   0x0041BEB0 (box) / 0x00493AC2 (position), CGraphicDataBank::GetGraphicMaxWidth / Height (virtual), CIEngine::SetPersistentPrimitive (virtual).
// Pragma (owner ruling 2026-12-08, EXTRA_RULES): the row-head optimize("s", on) sits before engine/CEnginePrimitive2DSprite.h and is
//   re-issued right after it, because that header's BOX_OWNER_SPEED block ends with optimize("", on); the owner accepted this form.
#include "fable_compiler.h"
#pragma optimize("s", on)    // the subtitle_renderer TU's size pragma (DrawButtonGraphics 0x0048E78E): the position-sprite ctor 0x00493AC2 is a size copy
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
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_C2DEXTENTSF
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_SUBTITLE_DRAW_PREPARE_PASS30
#define FABLE_RETAIL_SUBTITLE_DRAW_TEXT_BOX_PASS30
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
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CIENGINE_CONVERTSCREENPOS
#define FABLE_RETAIL_CIENGINE_CONVERTWORLDPOS
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH
// NF221 (family q12226 / q12402): the font pointer is the shared CCountedPointer<CFontBank> (engine/CCountedPointer.h,
//   RELEASEDATA_DECL_ONLY): its release 0x004057A0 is the out-of-line ?ReleaseData@?$CCountedPointer@VCFontBank@@@@QAEXXZ (FableWin.pdb; no
//   jmp thunk), called by the temporary's inline destructor (was ??1<CFontBank> bound there).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_FADE
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISOPEN_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONGRAPHICS
#define FABLE_RETAIL_CSUBTITLERENDERER_ISFLAGSET
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_GRAPHICBANK
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CDRAWQUESTINFO_MINIGAMETYPE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ISPERFORMINGREGIONLOADREALLY
#define FABLE_RETAIL_CPLAYER_RESPAWNDELAY
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitive2DSprite.h"
#pragma optimize("s", on)    // re-issued: the header's BOX_OWNER_SPEED block (box-sprite ctor 0x0041BEB0) ends with optimize("", on)
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CFontBank.h"
#include "engine/CFontManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"

// Free functions with no shared header (declare in the row; exact PDB spellings):
extern CDisplayManager* GPDisplayManager;                                // 0x013B8390 ?GPDisplayManager@@3PAVCDisplayManager@@A (reloc_bindings)

void CSubtitleRenderer::DrawBox(const CEnginePrimitivePrepareInfo& info,std::vector<CEnginePrimitiveHandle>& handles,const C2DBoxF& original_text_box,EEngine2DLayer layer)
{
 const CPlayerGuiDef& gui_def=CPlayerGui::PeekGuiDef();
 const CGraphicDataBank& graphics=CPlayerGui::Get().PeekGraphicBank();
 C2DBoxF text_box=original_text_box;
 float offset=GPDisplayManager->GetRenderTargetDimensions().X*0.0125f;
 text_box.TLX-=offset; text_box.TLY-=offset; text_box.BRX+=offset; text_box.BRY+=offset;
 float text_box_width=(text_box.GetWidth());
 float text_box_height=(text_box.GetHeight());
 C2DVector tl_pos=text_box.GetTLPos();
 CEnginePrimitive2DSprite tl_sprite(0,tl_pos,layer,gui_def.TextBoxTLGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[0],tl_sprite,0xc0);
 float tl_width=(float)graphics.GetGraphicMaxWidth(gui_def.TextBoxTLGraphic);
 float tr_width=(float)graphics.GetGraphicMaxWidth(gui_def.TextBoxTRGraphic);
 float tm_width=text_box_width-tr_width-tl_width;
 float tm_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxTMGraphic);
 C2DBoxF tm_box(C2DVector(tl_pos.X+tl_width,tl_pos.Y),C2DExtentsF(tm_width,tm_height));
 CEnginePrimitive2DSprite tm_sprite(0,tm_box,layer,gui_def.TextBoxTMGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[1],tm_sprite,0xc0);
 float tr_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxTRGraphic);
 float br_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxBRGraphic);
 C2DVector tr_pos=tl_pos+C2DVector(tl_width+tm_width,0.0f);
 CEnginePrimitive2DSprite tr_sprite(0,tr_pos,layer,gui_def.TextBoxTRGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[2],tr_sprite,0xc0);
 float tl_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxTLGraphic);
 float bl_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxBLGraphic);
 float ml_width=(float)graphics.GetGraphicMaxWidth(gui_def.TextBoxMLGraphic);
 float ml_height=text_box_height-tl_height-bl_height;
 C2DVector ml_pos=tl_pos+C2DVector(0.0f,tl_height);
 C2DBoxF ml_box(ml_pos,C2DExtentsF(ml_width,ml_height));
 if(ml_height>0.0f) {
 CEnginePrimitive2DSprite ml_sprite(0,ml_box,layer,gui_def.TextBoxMLGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[3],ml_sprite,0xc0);
 }
 float mr_width=(float)graphics.GetGraphicMaxWidth(gui_def.TextBoxMRGraphic);
 float mr_height=ml_height;
 float mr_coord_x=tl_pos.X+text_box_width-mr_width;
 C2DBoxF mr_box(C2DVector(mr_coord_x,ml_pos.Y),C2DExtentsF(mr_width,mr_height));
 if(ml_height>0.0f) {
 CEnginePrimitive2DSprite mr_sprite(0,mr_box,layer,gui_def.TextBoxMRGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[5],mr_sprite,0xc0);
 }
 C2DVector bl_pos(tl_pos.X,tl_pos.Y+tl_height+ml_height);
 CEnginePrimitive2DSprite bl_sprite(0,bl_pos,layer,gui_def.TextBoxBLGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[6],bl_sprite,0xc0);
 float bm_height=(float)graphics.GetGraphicMaxHeight(gui_def.TextBoxBMGraphic);
 float bm_coord_y=tl_pos.Y+text_box_height-bm_height;
 C2DBoxF bm_box(C2DVector(tl_pos.X+tl_width,bm_coord_y),C2DExtentsF(tm_width,bm_height));
 CEnginePrimitive2DSprite bm_sprite(0,bm_box,layer,gui_def.TextBoxBMGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[7],bm_sprite,0xc0);
 float br_width=(float)graphics.GetGraphicMaxWidth(gui_def.TextBoxBRGraphic);
 C2DVector br_pos(tl_pos.X+text_box_width-br_width,tl_pos.Y+text_box_height-br_height);
 CEnginePrimitive2DSprite br_sprite(0,br_pos,layer,gui_def.TextBoxBRGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[8],br_sprite,0xc0);
 if(ml_height>0.0f) {
  C2DBoxF back_box(tl_pos+C2DVector(tl_width,tl_height),C2DExtentsF(text_box_width-(tl_width*2.0f),text_box_height-(tl_height*2.0f)));
 CEnginePrimitive2DSprite back_sprite(0,back_box,(EEngine2DLayer)(layer+1),gui_def.TextBoxBackGraphic,0,ENGINE_PRIMITIVE_BLEND_ALPHA,ENGINE_INTERPOLATION_SET_0,0.0f,0.0f,255,255,255,255,2,C2DVector(0,0),C2DVector(0,0));
 info.Engine.SetPersistentPrimitive(handles[4],back_sprite,0xc0);
 }
}