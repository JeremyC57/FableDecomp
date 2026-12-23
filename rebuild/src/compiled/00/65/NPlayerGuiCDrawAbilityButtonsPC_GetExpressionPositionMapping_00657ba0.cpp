// NPlayerGui::CDrawAbilityButtonsPC::GetExpressionPositionMapping(std::vector<long>& mapping) -- fill the PC ability-button layout table: clear the vector and append 0, 1, -1
// Leaf: ?GetExpressionPositionMapping@CDrawAbilityButtonsPC@NPlayerGui@@IAEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00657ba0, 209 bytes, thiscall, `ret 4` (`this` unused).
// Identity (probable): Ego_r.pdb ?GetExpressionPositionMapping@CDrawAbilityButtonsPC@NPlayerGui@@IAEXAAV?$vector@J...@Z (protected, non-virtual); caller CDrawAbilityButtonsPC::DrawExpressionList 0x00657D90; bound only as the stand-in ?GetExpressionSlotOffsets@...@@QAEXAAULongVector@@@Z.
// Callees: memmove 0x00BFEAE6 (clear's __copy_trivial), std::vector<long>::_M_insert_overflow(pointer, const long&,
//   const __true_type&, size_type, bool) 0x00440990 (the bound protected IAE spelling).
// Shape (family L025): STLport 4.6 `clear()` = erase(begin(), end()) through __copy_trivial (`last == first ? result :
//   memmove(..) + n`), then three inline push_backs; the pushed temporaries and the empty __true_type tag are homed on the
//   dead `mapping` argument slot, which needs the same-TU noinline growth-path body below.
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_DECL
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
