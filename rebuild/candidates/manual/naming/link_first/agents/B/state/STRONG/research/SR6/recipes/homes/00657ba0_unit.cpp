// NPlayerGui::CDrawAbilityButtonsPC::DrawExpressionList(const CEnginePrimitivePrepareInfo&, float) -- draw the hero's expression grid: for a live hero with the expression component, scale by 0.75, fetch the expression list, and starting at the row after the scroll row draw every row that holds at least one expression, then wrap round to the rows before the scroll row, numbering the drawn rows consecutively
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657D90, length 653 bytes (`ret 8`).
// Callees: GetPlayer 0x00643D7C, CPlayer::PeekPControlledCreature 0x00487DD0, slot-offset fill 0x00657BA0 (same-TU stand-in body below),
//   LowerBound 0x004365B0 (const), CTCInventoryAbilities::GetPrioritisedExpressionDefs 0x005EED8C, DrawExpressionButton (virtual slot 9, 0x00658020),
//   CRT free 0x00BFEA14.
// Layout: as DrawExpressionButton 0x00658020 (Columns +0x28; hero component bits +0x20, map +0x44, life flags +0x91); the
//   expressions component scroll index +0x1b8. Modelled locally.
// Grade note: matched by advisor A3. The slot-offset fill is a same-TU noinline stand-in that reads Start/Finish/End before writing,
//   so the vector stops escaping and _M_start stays in ebp (rematerialised from the vector) as in retail; `long row = firstRow;` is
//   declared before `long drawn = firstRow - 1;`; the wrap-round scan runs on its own counter.
// Leaf: ?GetExpressionPositionMapping@CDrawAbilityButtonsPC@NPlayerGui@@IAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// P4A_R11B2: the self is the protected virtual override at vftable 0x0125A7D8 slot 7 (Ego_r + FableWin
//   ?DrawExpressionList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z; anchor the base body 0x006571B4
//   ?DrawExpressionList@CDrawAbilityButtons@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z): placeholder v07 becomes the declaration,
//   and the slot-9 DrawExpressionButton call (virtual, no symbol) passes the same const reference.
// Naming wave 31 (family dgp): GetPlayer is the non-const NPlayerGui::CDrawBase member ?GetPlayer@CDrawBase@NPlayerGui@@QAEAAVCPlayer@@XZ 0x00643D7C
//   (Ego_r.pdb / FableWin.pdb; returns CPlayer&), on a CDrawBase base of the local CDrawAbilityButtonsPC; was the invented
//   ?GetPlayer@CDrawAbilityButtonsPC@NPlayerGui@@QAEPAVCPlayer@@XZ
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ABILITY_CONTEXT_PASS23
#define FABLE_RETAIL_CPLAYERGUI_ISSHOWSPECIALABILITYBUTTONS
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_ANCHORS
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCINVENTORYABILITIES_PRIORITISED
#define FABLE_RETAIL_CTCINVENTORYABILITIES_HUDLEVEL
#define FABLE_RETAIL_CTCINVENTORYABILITIES_HUDEXPRESSIONLEVEL
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_USE
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#include "engine/EEnginePrimitiveType.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "engine/CIEngine.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/ThingAlive.h"
#include "engine/NPlayerGui_Graphics.h"

#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"

namespace NPlayerGui {
void CDrawAbilityButtonsPC::GetExpressionPositionMapping(std::vector<long>& mapping)
{
    mapping.clear();
    mapping.push_back(0);
    mapping.push_back(1);
    mapping.push_back(-1);
}
void CDrawAbilityButtonsPC::DrawExpressionList(const CEnginePrimitivePrepareInfo& info, float scale)
{
    const CThingPlayerCreature* hero = GetPlayer().PeekPControlledCreature();
    if (hero == 0 || hero->IsDead())
        return;
    std::vector<long> offsets;
    GetExpressionPositionMapping(offsets);
    const CTCInventoryAbilities* tc;
    if (hero->PeekTC(TCI_HERO_ABILITIES, &tc) && tc) {
            scale *= 0.75f;
            std::vector<long> expressions;
            tc->GetPrioritisedExpressionDefs(expressions);
            long firstRow = tc->GetHUDAssignedExpressionLevel() / Columns + 1;
            long rows = (long)expressions.size() / Columns * Columns / Columns;
            long row = firstRow;
            long drawn = firstRow - 1;
            for (; row < rows; ++row) {
                bool any = false;
                long col;
                for (col = 0; col < Columns; ++col) {
                    unsigned int index = offsets[col] + row * Columns - 1;
                    if (index < expressions.size() && expressions[index] > 0) {
                        any = true;
                        break;
                    }
                }
                if (any) {
                    ++drawn;
                    for (col = 0; col < Columns; ++col)
                        DrawExpressionButton(info, expressions, col, offsets[col] + row * Columns - 1, drawn - firstRow, scale);
                }
            }
            for (long row2 = 0; row2 < firstRow - 1; ++row2) {
                bool any = false;
                long col;
                for (col = 0; col < 3; ++col) {
                    unsigned int index = offsets[col] + row2 * Columns - 1;
                    if (index < expressions.size() && expressions[index] > 0) {
                        any = true;
                        break;
                    }
                }
                if (any) {
                    ++drawn;
                    for (col = 0; col < Columns; ++col)
                        DrawExpressionButton(info, expressions, col, offsets[col] + row2 * Columns - 1, drawn - firstRow, scale);
                }
            }
    }
}
}
