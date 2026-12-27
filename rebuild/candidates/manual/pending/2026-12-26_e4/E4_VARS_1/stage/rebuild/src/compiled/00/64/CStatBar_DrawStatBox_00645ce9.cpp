// NPlayerGui::CStatBar::DrawStatBox(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& bank, const C2DVector& pos, long graphic, long value, long effect, const CWideString& text, unsigned char alpha, bool withText, bool flag) -- draw the box through the static helper, place the change text (right-aligned under the box when shown) and keep the box's particle effect alive at the text position
// Leaf: ?DrawStatBox@CStatBar@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@JJJABVCWideString@@E_N4@Z
// Naming (NF173, 2026-11-20): q11968: 0x00AED090 is Ego_r.pdb 0x00AB1EE0 / FableWin.pdb 0x02F072A0 ?Set2DPosition@CParticleEmitter@NParticleEngine@@QAEXABVC2DVector@@W4EEngine2DLayer@@@Z (position by const reference); respelled in place, bytes unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00645CE9, 578 bytes, `ret 28h`, unbiased ebp frame (push ebp / mov ebp,esp / sub esp,48h ... `leave`).
// Pragma (NFB10 run statbar2, B's B12B note): the row-head optimize("s", on) is the TU's size setting (B's same-TU 0x00645853 sets the
//   same); VC7.1 chooses this frame itself under it, so the former optimize("y", off) was redundant and is gone. No included block
//   resets optimize (cl /E: the row-head pragma is the only optimize pragma in the TU). Strict + non-strict RELOCATION_MATCH as before.
// Callees: the static DrawStatBox 0x00645853 (__fastcall: info in ecx, handles in edx), PeekGuiDef 0x00438570 (__fastcall),
//   CDisplayManager::GetRenderTargetDimensions 0x009BEDC0 (display @ 0x013B8390), CFontBank::GetStringWidth 0x0048DA62
//   (result unused), the bank's virtual slots +0x5c / +0x60, CBaseIntelligentPointer::GetPItem 0x00A01B50, CParticleEmitter
//   Kill 0x00AEE8C0 / Set2DPosition 0x00AED090, CIntelligentPointer<T>(T*) 0x00655318 / operator= 0x0065533C,
//   ~CBaseIntelligentPointer 0x00A01C10, CRightHandedSet(up, forward) 0x00487050, NParticleEngine::GetParticleEmitterManager 0x00AEAAF0 /
//   Create2DEmitter 0x00AEB790. Float 0.5f 0x0122F59C, 2^32 0x0122DCB4.
// Layout: as the landed ClearGraphics 0x00645F8D (PrimitiveHandles +0x30, Effects +0x3c) and DrawMoney: def pointer +4
//   (its effect offset C2DVector at +0x528), last effect +0x5c; CPlayerGuiDef (retail) +0x2c8 float, +0x2cc / +0x2e4 graphic
//   indices, +0x2d0 / +0x2d8 C2DVector offsets; the game UI's font bank at +0x138.
// Naming (NF198, 2026-11-20, q11974): the local CFontBank::GetStringWidth is const (Ego_r.pdb 0x00496B2A + FableWin.pdb 0x01A6BC18
//   ?GetStringWidth@CFontBank@@QBEMABVCWideString@@@Z, engine/CFontBank.h); respelled in place, was the non-const QAE form.
// NFB8 (run statbar): on the shared engine/NPlayerGui_CStatBar.h / NPlayerGui_CStatBase.h (GuiDef +4, PrimitiveHandles +0x30, Effects
//   +0x3c, OldEffectIndex +0x5c; both PDBs) with the opt-in FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW for the protected static overload
//   0x00645853 (Ego_r.pdb / FableWin.pdb ?DrawStatBox@CStatBar@NPlayerGui@@KIX...: was a local CRetailVector spelling), the shared
//   CPlayerGuiDef (StatBoxMaxWidth +0x2c8, StatBoxMiddleGraphic +0x2cc, StatBoxLeftOffset +0x2d0, StatBoxRightOffset +0x2d8,
//   StatBoxEndGraphic +0x2e4, StatUpdateEffectOffset +0x528), CGraphicDataBank (GetGraphicMaxWidth / GetGraphicMaxHeight, slots +0x5c /
//   +0x60), CIntelligentPointer, CParticleEmitter, CParticleEmitterManager, CRightHandedSet, CFontBank and CDisplayManager. Parameter
//   names as the landed CCrimeStatBar override 0x0064619F (Ego_r.pdb). Was a local CStatBar / CStatBarDef / CPlayerGuiDef model.
#pragma optimize("s", on)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_CREATE2D
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_CREATE2D
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_STRING_HELPERS
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKFONTBANK
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_STATIC_DRAW
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CFontBank.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CRightHandedSet.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/NPlayerGui_CStatBar.h"
extern CDisplayManager* GPDisplayManager;                    // 0x013B8390

void NPlayerGui::CStatBar::DrawStatBox(const CEnginePrimitivePrepareInfo& info, const CGraphicDataBank& graphic_bank,
    const C2DVector& tl_pos, long icon_graphic, long border_graphic, long effect_index, const CWideString& stat_text,
    unsigned char alpha, bool mirror, bool centre)
{
    DrawStatBox(info, PrimitiveHandles, tl_pos, icon_graphic, stat_text, border_graphic, alpha, mirror, centre, false);
    C2DVector textPos(0.0f, 0.0f);
    if (icon_graphic > 0) {
        if (mirror) {
            const CPlayerGuiDef* def = (&CPlayerGui::PeekGuiDef());
            const CFontBank* font = &CPlayerGui::Get().PeekFontBank();
            C2DVector corner = tl_pos;
            corner.X = (float)GPDisplayManager->GetRenderTargetDimensions().X - corner.X;
            corner += def->StatBoxLeftOffset;
            float boxWidth = (float)graphic_bank.GetGraphicMaxWidth(icon_graphic);
            float textWidth = def->StatBoxMaxWidth;
            font->GetStringWidth(stat_text);
            graphic_bank.GetGraphicMaxHeight(def->StatBoxMiddleGraphic);
            float edge = (float)graphic_bank.GetGraphicMaxWidth(def->StatBoxEndGraphic);
            textPos = C2DVector((textWidth - edge) + (corner.X + boxWidth * 0.5f), corner.Y) + def->StatBoxRightOffset;
        } else {
            textPos = tl_pos;
        }
    }
    if (!effect_index || effect_index != OldEffectIndex) {
        if (Effects[0] != 0) {
            Effects[0].Get()->Kill();
            Effects[0] = static_cast<NParticleEngine::CParticleEmitter*>(0);
        }
    }
    if (effect_index > 0) {
        if (Effects[0] == 0)
            Effects[0] = NParticleEngine::GetParticleEmitterManager().Create2DEmitter(effect_index, textPos + GuiDef.StatUpdateEffectOffset,
                ENGINE_2D_LAYER_1, true, CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f)));
        if (Effects[0] != 0)
            Effects[0].Get()->Set2DPosition(textPos + GuiDef.StatUpdateEffectOffset, ENGINE_2D_LAYER_1);
    }
    OldEffectIndex = effect_index;
}
