// Leaf: ?OnUnhovered@CMenuEntry@NUISystem@@MAEXXZ
// NUISystem::CMenuEntry::OnUnhovered() -- PC style: stop observing the six click/key events; always unlink this entry from the global hovered list
// Retail 0x0053D970, 177 bytes (vtable 0x0124662C slot 144). Callees: LoadAndReturnDef (slot 108), CHoverable::IgnoreEvent
// (observer slot 4, +0x10 on this+4), free 0x00BFEA14 (MSVCR71 import) for the list node. The hovered list at 0x013B8AD4 is
// std::list<CHoverable*> CHoverable::GAlreadyHovered (Ego_r.pdb, protected static): find(this), then erase.
// Classes: engine/NUISystem_CMenuEntry.h and engine/NUISystem_CUIDef.h.
// Name: Ego_r.pdb ?OnUnhovered@CMenuEntry@NUISystem@@MAEXXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMENUENTRY_OVERRIDES
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "stlport/fable_algorithm.h"
#include "engine/NUISystem_CMenuEntry.h"

namespace NUISystem {
void CMenuEntry::OnUnhovered()
{
 if (LoadAndReturnDef()->PCStyle) {
  IgnoreEvent((EEvent)0x1a);
  IgnoreEvent((EEvent)0x1f);
  IgnoreEvent((EEvent)0x1c);
  IgnoreEvent((EEvent)0x1b);
  IgnoreEvent((EEvent)0x20);
  IgnoreEvent((EEvent)0x1d);
 }
 std::list<CHoverable*>::iterator it = std::find(GAlreadyHovered.begin(), GAlreadyHovered.end(), this);
 if (it != GAlreadyHovered.end())
  GAlreadyHovered.erase(it);
}
}