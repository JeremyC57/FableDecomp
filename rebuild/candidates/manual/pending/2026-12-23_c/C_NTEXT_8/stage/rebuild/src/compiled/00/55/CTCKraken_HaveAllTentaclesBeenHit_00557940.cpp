// NUISystem::CKeyRedefiner::IsUndefined() const -- whether the redefined control is a keyboard key and no key is set
// Leaf: ?IsUndefined@CKeyRedefiner@NUISystem@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00557940. Members: Definition +0x1a4, its ControllerType +0x04 and KeyboardKey +0x08.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_ISUNDEFINED_DECL
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/NUISystem_CKeyRedefiner.h"

bool NUISystem::CKeyRedefiner::IsUndefined() const
{
    if (Definition.ControllerType != CONTROLLER_KEYBOARD)
        return false;
    if (Definition.KeyboardKey)
        return false;
    return true;
}
