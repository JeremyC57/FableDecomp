#ifdef FABLE_RETAIL_CONTROL_SCHEME_PASS32
#ifndef PASS32_SCHEME_CCONTROLSDEF_H
#define PASS32_SCHEME_CCONTROLSDEF_H
#include "engine/CParentDefClassBase.h"
#include "engine/CActionInputControl.h"
#include "stlport/fable_containers.h"
class CControlsDef : public CParentDefClassBase {
public:
    std::vector<CActionInputControl> Controls;
    bool ToggleZTarget, ToggleSpells, ToggleSneak, ToggleExpressionMenu, ToggleExpressionShift, FlourishNeedsAttackButtonHeld;
};
#endif
#else

#endif
