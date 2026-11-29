// Leaf: ?Activate@CNavQuadTree@@QAEXXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00a762e0` replaced by the shared header
//   engine/CNavQuadTree.h (declaration line 84, opt-in FABLE_RETAIL_CNAVQUADTREE + FABLE_RETAIL_NAV_ACTIVATE_MAP_PASS30); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00a762e0@@QAEXXZ. Fields by offset: f -> Activated.
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_NAV_ACTIVATE_MAP_PASS30
#include "engine/CNavQuadTree.h"
void CNavQuadTree::Activate()
{ this->Activated = 1u; }