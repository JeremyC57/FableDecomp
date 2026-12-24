import os; exec(open(os.environ['L']+'/gsd/base.py').read())
Q=D('CCHARSTRING','DEF_CLASS_BASE','CCLASS','BASE_OBJECT','CDEFSTRINGTABLE','CRESOURCELIST','CRESOURCE','CDEFINITIONMANAGER','CGAMEDEFINITIONMANAGER','CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY','CDEFPOINTER_SETDYNAMICCAST_REREAD','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CLOTHING_DEFS','CINVENTORYITEMDEF_STATGETTYPENAME','CINVENTORYITEMDEF_TYPENAME_INLINE')
put('005bd82e',Q+D('CTHING','CWORLD','CWORLD_PEEKDEFINITIONMANAGER','CMAINGAMECOMPONENT','CMAINGAMECOMPONENT_WORLD')+I('fable_string.h','engine/CItem.h','engine/CSubDefClassBase.h','engine/CDefPointer.h','engine/CThingBaseDef.h','engine/CInventoryItemDef.h','engine/CGameDefinitionManager.h','engine/CDefClassBase_GetSubDef.h','engine/CWorld.h','engine/CMainGameComponent.h')+'''#pragma optimize("s", on)
namespace NInventory {
class CItem : public ::CItem {                     // NInventory::CItem (Ego_r.pdb / FableWin.pdb) over the shared engine/CItem.h layout
private:
    CDefPointer<const CInventoryItemDef> GetInventoryItemDef() const;   // Ego_r.pdb
};
}

CDefPointer<const CInventoryItemDef> NInventory::CItem::GetInventoryItemDef() const
{
    if (NumberOfItems > 0) {
        CDefPointer<const CThingBaseDef> def;
        CMainGameComponent::Get()->PeekWorld().PeekDefinitionManager().GetDef(ItemType, &def);
        CDefPointer<const CInventoryItemDef> sub;
        def->GetSubDef(&sub);
        return sub;
    }
    return CDefPointer<const CInventoryItemDef>();
}
''')
put('005d94b0',Q+D('CTCBASE','CTCINVENTORYITEM','CTCINVENTORYITEM_CACHEDEF','CDEFPOINTER_RELEASE_SELFDELETING_POINTEE','CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22','CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY','CDEFCLASSBASE_GETSUBDEF_CINVENTORYITEMDEF_SIZE_BODY','CDEFPOINTER_CINVENTORYITEMDEF_RELEASE_SIZE_BODY','INVENTORY_ITEM_CACHE_STORAGE_PASS33')+I('fable_string.h','engine/CSubDefClassBase.h','engine/CDefPointer.h','engine/CThingBaseDef.h','engine/CInventoryItemDef.h','engine/CGameDefinitionManager.h','engine/CDefClassBase_GetSubDef.h','engine/CTCInventoryItem.h')+'''
bool __fastcall CTCInventoryItem::CacheDef(long defIndex)
{
    if (defIndex > 0 && defIndex == MostRecentDefIndexCached)
        return true;
    CDefPointer<const CThingBaseDef> thingDef;
    if (CGameDefinitionManager::Get().GetDef(defIndex, &thingDef)) {
        CDefPointer<const CInventoryItemDef> itemDef;
        if (thingDef->GetSubDef(&itemDef)) {
            MostRecentDefIndexCached = defIndex;
            MostRecentThingDef = thingDef;
            MostRecentInventoryItemDef = itemDef;
            return true;
        }
    }
    return false;
}
''')
