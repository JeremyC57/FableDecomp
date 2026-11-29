// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00b59750` replaced by the shared header
//   engine/CEngineComponent.h (declaration line 42, opt-in FABLE_RETAIL_CENGINECOMPONENT + FABLE_RETAIL_CENGINECOMPONENT_HP7_DECLS); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00b59750@@QAEXK@Z. Fields by offset: f -> GlobalPointerAddress.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT_HP7_DECLS
#include "engine/CEngineComponent.h"
// Leaf: ?SetGlobalComponentPointer@CEngineComponent@@QAEXPAPAX@Z
void CEngineComponent::SetGlobalComponentPointer(void * * v)
{ this->GlobalPointerAddress = v; }