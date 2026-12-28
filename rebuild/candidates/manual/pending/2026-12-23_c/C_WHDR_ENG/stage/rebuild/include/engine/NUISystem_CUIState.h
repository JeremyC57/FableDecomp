#ifndef FABLE_ENGINE_NUISYSTEM_CUISTATE_H
#define FABLE_ENGINE_NUISYSTEM_CUISTATE_H
#include "rebuild_abi.h"
#include "engine/NUISystem_enums.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
namespace NUISystem {
class CUIStateDef;
// Layout: original class record and native state reads; complete size 0x24.
class CUIState {
public:
    CUIState();
#ifndef FABLE_RETAIL_CUISTATE_IMPLICIT_COPY
    CUIState(const CUIState&);
#endif
    // FABLE_RETAIL_CUISTATE_IMPLICIT_COPY (agent4008, row 0x0060EEB0 ConstructPCMapList): the copy constructor is the implicit
    // member-wise one. Retail copies the state into the pair<const unsigned long, CUIState> member by member with no call
    // (0x00611349..0x0061140C: StateChangeFlag, StateChangeType, Position, Zoom, the four Colour bytes, UpdateTime, LinearChange).
    CUIState(const CUIStateDef&);
    bool operator==(const CUIState&) const;
    unsigned long StateChangeFlag; // +00
    EStateChangeType StateChangeType; // +04
    C2DVector Position; // +08
    C2DVector Zoom; // +10
    CRGBColour Colour; // +18
    float UpdateTime; // +1c
    bool LinearChange; // +20
};
FABLE_STATIC_ASSERT_AT(24, sizeof(CUIState)==0x24);
}
#ifdef FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY
// Opt-in (rows 0x0060C900 0x0060EEB0 CTCInventoryMap::ConstructMapList / ConstructPCMapList): the copy constructor's body, so that a speed file may expand it
// (0x00611349..0x0061140C) while its out-of-line copy is the size code with a frame of 0x00429E29 (Ego_r.pdb / FableWin.pdb ??0CUIState@NUISystem@@QAE@ABV01@@Z; the text
// of that row). An implicit copy constructor takes the file's mode and gives other bytes. Needs both CRGBColour switches of that row, not FABLE_RETAIL_CUISTATE_IMPLICIT_COPY.
// Ends with optimize("", on): include it above any optimize pragma of the row.
#if defined(FABLE_RETAIL_CUISTATE_IMPLICIT_COPY) || !defined(FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22) || !defined(FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26)
#error FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY needs FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22 and _ORIGINAL_COPY_FORCEINLINE_PASS26, and not FABLE_RETAIL_CUISTATE_IMPLICIT_COPY
#endif
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
namespace NUISystem {
inline CUIState::CUIState(const CUIState& other)
    : StateChangeFlag(other.StateChangeFlag), StateChangeType(other.StateChangeType), Position(other.Position),
      Zoom(other.Zoom), Colour(other.Colour), UpdateTime(other.UpdateTime), LinearChange(other.LinearChange)
{
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif // FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY
#endif
