// Leaf: ??1CComponent@NUISystem@@UAE@XZ
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_GETDATAFROMDEF
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CManager.h"
using namespace NUISystem;
// STLport 4.6 _list.c list<_Tp>::remove, the explicit specialisation for list<CActionParam*> with the _list.c body (inline: retail expands
// it in ~CComponent, 0x00532DB7..0x00532DE8).
template <> inline void std::list<CActionParam*>::remove(CActionParam* const& __val)
{
    iterator __first = begin();
    iterator __last = end();
    while (__first != __last) {
        iterator __next = __first;
        ++__next;
        if (__val == *__first) erase(__first);
        __first = __next;
    }
}

CComponent::~CComponent()
{
    for (std::list<CCountedPointer<CAction> >::iterator it = ActionsIAmParamOf.begin(); it != ActionsIAmParamOf.end(); ++it) {
        (*it)->UIActionParams.remove(this);
        (*it)->Valid = false;
    }
    CManager::GetInstance()->RemoveObserver(this);
    if (PParentViewport)
        PParentViewport->FakeChildDying(this);
    if (PPositionParent)
        PPositionParent->PositionChildDying(this);
    for (std::set<CComponent*>::iterator pc = PositionChildren.begin(); pc != PositionChildren.end(); ++pc)
        (*pc)->PositionParentDying(this);
    std::list<CCountedPointer<CAction> >* actions = PActionsOnDestruction;
    if (actions) {
        for (std::list<CCountedPointer<CAction> >::iterator it = actions->begin(); it != actions->end(); ++it)
            CManager::GetInstance()->Action(*it);
    }
    delete PActionsOnDestruction;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        if (this == Children[i]->GetParent())
            Children[i]->SetParent(0);
    }
    for (unsigned long i = 0; i < ChildrenToDelete.size(); ++i) {
        if (this == ChildrenToDelete[i]->GetParent()) {
            ChildrenToDelete[i]->SetParent(0);
            if (ChildrenToDelete[i]->Deletion.Method == CDeletion::UI_DO_NOT_DELETE)
                ChildrenToDelete[i]->ChangeState(0);
        }
    }
}
