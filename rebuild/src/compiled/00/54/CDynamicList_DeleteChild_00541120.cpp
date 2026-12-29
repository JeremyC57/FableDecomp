// NUISystem::CDynamicList::RemoveChild(unsigned long) -- remove child from scrolling list and adjust selection before base deletion
// Retail: Fable.exe @ 0x00541120, 268 bytes, `ret 4`; slot 64 of the vtable 0x01246E44.
// Layout: engine/NUISystem_CDynamicList.h: Children +0xb0 (CComponent), BInitialised +0x15c, TopIndex +0x168, SelectionIndex +0x16c,
//   ScrollingChildren +0x174.
// Callees: ResetPositions 0x005416B0 (slot 142), CComponent::RemoveChild 0x00533BC0, std::__find over CComponent* 0x00535FE4
//   (stlport/fable_algorithm.h, FIND_RANDOM_DISPATCH + FIND_NOINLINE_BODY), memmove 0x00BFEAE6 out of vector::erase, which is expanded here.
// PDB names list CDynamicList::RemoveChild, DeleteChild, GetDataFromDef consecutively; the slots 64 and 148 tell the two index domains apart.
// Leaf: ?RemoveChild@CDynamicList@NUISystem@@UAEXK@Z
// FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW: STLport's __copy_trivial is an inline __fastcall function, as in Fable.exe (0x00405BA0). The
//   speed-optimized function here expands it, the size-optimized copy of vector<CComponent*>::erase calls it, as its home 0x00485468 does.
#include <stddef.h>
#include <string.h>
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/NUISystem_CDynamicList.h"

namespace NUISystem {
void CDynamicList::RemoveChild(unsigned long index)
{
    if (index < Children.size()) {
        CComponent* child = Children[index].Get();
        std::vector<CComponent*>::iterator found = std::find(ScrollingChildren.begin(), ScrollingChildren.end(), child);
        if (found != ScrollingChildren.end()) {
            long scrollingIndex = found - ScrollingChildren.begin();
            ScrollingChildren.erase(found);
            if (SelectionIndex > scrollingIndex)
                --SelectionIndex;
            else if ((unsigned long)SelectionIndex >= ScrollingChildren.size()) {
                if (ScrollingChildren.size())
                    SelectionIndex = ScrollingChildren.size() - 1;
                else
                    SelectionIndex = 0;
            }
            if (TopIndex > SelectionIndex)
                --TopIndex;
            if (BInitialised)
                ResetPositions();
        }
        CComponent::RemoveChild(index);
    }
}
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
