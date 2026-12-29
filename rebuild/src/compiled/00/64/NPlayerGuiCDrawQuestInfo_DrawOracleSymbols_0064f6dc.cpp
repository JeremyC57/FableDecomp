// NPlayerGui::CDrawQuestInfo::DrawOracleSymbols native64F6DC,288 bytes.
// Actual Gui/GuiDef/CIEngine/PersistentPrimitive headers. Sprite, PrepareInfo, Handle and CDrawQuestInfo come from their engine headers too.
// Native list head40 and handle vector44: base vector shrinks4, list12->4 vs donor44/50.
// Definition OraclePos594/Offset59C vs donor5D0/5D8; globalGui13B8790 Alpha2A0 vs donor2B4.
// GFAnchorToTopRight643CA1 genuine fastcall class return: viewport width + X - 640, Y preserved (PDB name confirmed).
// Sprite ctor493AC2 exact 16-parameter signature donor49C7E3; full84byte PDB/native layout.
// Engine nativeVT12A0F3C slot23/+5C = B23BC0 SetPersistentPrimitive(handle&,constprimitive&,ulong), nonconst.
// Resize443F90; PeekGuiDef438570; alpha255 float1230014 and ftolBFEA70.
// Leaf: ?DrawOracleSymbols@CDrawQuestInfo@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_NPLAYERGUI_ANCHORS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CDRAWQUESTINFO_DRAWORACLESYMBOLS_DECL
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s",on)
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/NPlayerGui_Graphics.h"
#pragma optimize("y",off)

namespace NPlayerGui {
void CDrawQuestInfo::DrawOracleSymbols(const CEnginePrimitivePrepareInfo& info)
{
    if (OracleSymbols.empty())
        return;
    SetAsDrawing(true);
    const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
    OraclePrimitiveHandles.resize(OracleSymbols.size());
    C2DVector position = GFAnchorToTopRight(gui_def.OracleSymbolPos);
    std::list<long>::iterator it = OracleSymbols.begin();
    if (it == OracleSymbols.end())
        return;
    unsigned long i = 0;
    const C2DVector uv_offsets_end(0.0f, 0.0f);
    const C2DVector uv_offsets_start(0.0f, 0.0f);
    do {
        CEnginePrimitive2DSprite sprite(0, C2DVector(position), ENGINE_2D_LAYER_6, *it, 0, ENGINE_PRIMITIVE_BLEND_ALPHA,
            ENGINE_INTERPOLATION_SET_0, 0.0f, 0.0f, CPlayerGui::Get().GetAlpha(), 255, 255, 255, 2, uv_offsets_start, uv_offsets_end);
        info.Engine.SetPersistentPrimitive(OraclePrimitiveHandles[i], sprite, 0xc0);
        ++it;
        position += gui_def.OracleSymbolOffset;
        ++i;
    } while (it != OracleSymbols.end());
}
}
