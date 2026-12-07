// CCreatureAction_StealThingFromShop::PerformAction() -- steal the live shop item: when the creature's inventory cannot take it, show "You already have this item!" (single-holding items) or the no-room message as a 3-second subtitle; otherwise create a copy of the item at the creature, add it to that inventory, post message 0x1c (delay 0x32) from the thief to the item's owner (the CTCOwnedEntity::POwner) and make a SIMPLE_NOISE
// Leaf: ?PerformAction@CCreatureAction_StealThingFromShop@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00849700, 719 bytes, virtual PerformAction, plain `ret`. Ego_r.pdb 0x00524AA0
//   ?PerformAction@CCreatureAction_StealThingFromShop@@UAEXXZ; the item is the PDB's PThingToSteal (CIntelligentPointer<CThing>, retail +0xa8).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 / const copy
//   0x004365B0, CTCInventoryItem::GetInventoryType 0x005D9030 / GetMaxNumberOfItems 0x005D9050 / AddToInventory 0x005D8D50, puts 0x00BFEAF2 +
//   abort 0x00BFEAEC (STLport bitset<274>::test range check, "bitset"), NInventory::CTCInventoryBase::IsSpaceInInventoryForItem 0x005BF2ED,
//   CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / operator=(const char*) 0x0099EFE0 / ~ 0x0099EAE0, CThing::PeekComponent
//   0x004C7A70, CSubtitleRenderer::SetText 0x00492ED1 on CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get() 0x013B8790 (+0x18
//   SubtitleRenderer), CThing::GetPos 0x004C73D0, CThingObject::Create 0x00703210 (__fastcall), CCreatureActionBase::GetWorld 0x00692940
//   (CWorld +0x60 PMessageEventManager), CMessageEventManager::AddMessage 0x00687540, CThingCreatureBase::MakeNoise 0x00662110.
// Agent BEH33 (2026-12-07): ported onto the shared headers. The row-local CCharString / CThing / CThingObject / CThingCreatureBase /
//   CMainGameComponent / CTCInventoryItem / NInventory::CTCInventoryBase / CSubtitleRenderer / CPlayerGui / CMessageEventManager / CWorld /
//   CTCOwnedEntity / CCreatureActionBase models and the descriptive GetCheckedTC / GetTC / GetInterface / CreateThingAt helpers are gone for
//   the engine headers (CThing.h GetTC / PeekTC, CCreatureActionBase.h retail 0xa8 view). The class has no engine header: declared here on
//   the shared base (the 0x00848500 precedent) with its Ego_r member PThingToSteal. 0x004C7A70 binds the PDB
//   ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (Ego_r + FableWin; was the made-up ?PeekComponent@CThing@@QAEPAVCMainGameComponent@@XZ).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_ADDTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYITEM_GETMAXNUMBEROFITEMS_MEMBER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventManager.h"
#include "engine/CCreatureActionBase.h"

class CCreatureAction_StealThingFromShop : public CCreatureActionBase {
public:
    virtual void PerformAction();
protected:
    CIntelligentPointer<CThing> PThingToSteal;               // +0xA8 (Ego_r +0xB4)
};

void CCreatureAction_StealThingFromShop::PerformAction()
{
    if (PThingToSteal.Get() && !PThingToSteal->IsDead()) {
        const CTCInventoryItem* ptc_item;
        static_cast<const CThing*>(PThingToSteal.Get())->PeekTC(TCI_INVENTORY_ITEM, &ptc_item);
        NInventory::CTCInventoryBase* ptc_inventory;
        PCreature->GetTC(ptc_item->GetInventoryType(), &ptc_inventory);
        if (!ptc_inventory->IsSpaceInInventoryForItem(PThingToSteal->GetDefGlobalIndex())) {
            CCharString message;
            if (ptc_item->GetMaxNumberOfItems() == 1)
                message = "You already have this item!";
            else
                message = "You don't have room in your inventory for this item!";
            const CMainGameComponent& component = PCreature->PeekComponent();
            CPlayerGui::Get().GetSubtitleRenderer().SetText(component.PeekCutSceneMainFont(), message, 0, 3.0f, false, true);
            return;
        }
        CThingObject* pcopy = CThingObject::Create(PThingToSteal->GetDefGlobalIndex(), PCreature->GetPos(), PCreature->GetPlayerNumber(), 0, 0, "");
        CTCInventoryItem* ptc_copy_item;
        pcopy->GetTC(TCI_INVENTORY_ITEM, &ptc_copy_item);
        ptc_copy_item->AddToInventory(*ptc_inventory, false, true, 0, false, false);
        CTCOwnedEntity* ptc_owned;
        PThingToSteal->GetTC(TCI_OWNED_ENTITY, &ptc_owned);
        CThing* powner = ptc_owned->GetPOwner();
        CThingCreatureBase* pthief = PCreature.Get();
        CMessageEventManager& manager = GetWorld().GetMessageEventManager();
        manager.AddMessage((EMessageEventType)0x1c, 0x32, pthief->GetPos(), PCreature.Get(), powner, 0.0f, 0.0f, 0);
        PCreature->MakeNoise("SIMPLE_NOISE");
    }
}
