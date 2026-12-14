// CInputTypeMouseWheelMovementDownEvent::IsEventOfThisType(const CInputEvent& event) const -- a wheel event moving down past the dead zone
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe @ 0x0066F5C0, 55 bytes, vtable 0x01231880 slot 3, __thiscall `ret 4`.
// The event's type (CInputEvent accessor 0x00A03B40, +0x28; manifest label CWorld::DrawGetEnvironment is propagated)
// must be 14 (mouse wheel), and its float value (accessor 0x00A03BB0, +0x14) must be below minus the input dead
// zone 0.0001f held in a global (0x0129BA3C): VC loads the global and negates it (`fchs`) instead of folding a
// constant, so it is an extern const float, not a literal. `<` gives `test ah,5 ; jp`.
// Class-model move (NF322, 2026-11-23): defined on the real class of engine/CInputTypeMouseWheelMovementDownEvent.h under FABLE_RETAIL_CINPUTTYPEMOUSEWHEELMOVEMENTDOWNEVENT_VIRTUAL_MODEL (the opt-in polymorphic model;
//   was CInputTypeMouseWheelMovementDownEvent_Methods::IsEventOfThisType); the retail RTTI vftable placement names this PDB member here.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/0066f5c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsEventOfThisType@CInputTypeMouseWheelMovementDownEvent@@UBE_NABVCInputEvent@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINPUTTYPEMOUSEWHEELMOVEMENTDOWNEVENT_VIRTUAL_MODEL
#include "engine/CInputTypeMouseWheelMovementDownEvent.h"
#define FABLE_RETAIL_INPUT_WHEEL_PASS33
#include "engine/CInputEvent.h"
extern const float DELTA_NOTIONAL_ZERO;
bool CInputTypeMouseWheelMovementDownEvent::IsEventOfThisType(const CInputEvent& event) const {
    const EInputEventType wheel = static_cast<EInputEventType>(14);
    if (event.GetType() == wheel) {
        float movement=event.GetMouseWheelMovement();
        if (movement < -DELTA_NOTIONAL_ZERO) return true;
    }
    return false;
}
