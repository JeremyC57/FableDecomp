// CTCInGameMenu::IsSaveMenuReceivingInput() const -- whether a child "COMPONENT_SAVE" of a component goes to state 3
// Leaf: ?IsSaveMenuReceivingInput@CTCInGameMenu@@QBE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0047D6F2, 153 bytes.
// Callees: the constructor 0x0042ABAF and the destructor 0x0042ABCA of the list base, FindAllChildren (slot 5), GetTargetStateIndex (slot 87).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
#define FABLE_RETAIL_CTCINGAMEMENU_RECEIVINGINPUT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CTCInGameMenu.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

bool CTCInGameMenu::IsSaveMenuReceivingInput() const
{
    for (unsigned long i = 0; i < Components.size(); ++i) {
        std::list<NUISystem::CComponent*> found;
        Components[i]->FindAllChildren(CCharString("COMPONENT_SAVE", -1), found);
        for (std::list<NUISystem::CComponent*>::iterator it = found.begin(); it != found.end(); ++it) {
            NUISystem::CComponent* child = *it;
            if (child && child->GetTargetStateIndex() == 3)
                return true;
        }
    }
    return false;
}
