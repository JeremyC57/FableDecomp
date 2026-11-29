// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00a9d740` replaced by the shared header
//   engine/C3DAnimationManager.h (declaration line 89, opt-in FABLE_RETAIL_C3DANIMATIONMANAGER_HP7_DECLS); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00a9d740@@QAEXXZ. Fields by offset: f -> MeshBank.
#define FABLE_RETAIL_C3DANIMATIONMANAGER_HP7_DECLS
#include "engine/C3DAnimationManager.h"
// Leaf: ?Uninitialise@C3DAnimationManager@@QAEXXZ
void C3DAnimationManager::Uninitialise()
{ this->MeshBank = 0u; }