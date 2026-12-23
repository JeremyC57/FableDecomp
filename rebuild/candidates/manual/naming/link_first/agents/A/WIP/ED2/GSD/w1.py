import os,glob,re,subprocess
os.chdir(os.environ['W']); g=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
head=lambda a:subprocess.run(['git','show','HEAD:'+g(a)],capture_output=True,text=True).stdout
def put(a,body):
    s=head(a); c=re.match(r'(?://[^\n]*\n|\n)+',s)[0]; open(g(a),'w').write(c.rstrip('\n')+'\n'+body)
D=lambda *x:''.join('#define FABLE_RETAIL_%s\n'%i for i in x); I=lambda *x:''.join('#include "%s"\n'%i for i in x)
B=D('CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CSHOPDEF_STATGETTYPENAME_INLINE','BASE_OBJECT','CTCBASE','DEF_CLASS_BASE','CTHING','CCHARSTRING','CDEFSTRINGTABLE','STLP_LIST','CDEFINITIONMANAGER','CDEFCLASSBASE_GETSUBDEF_NOINLINE','CGAMEDEFINITIONMANAGER','CRESOURCELIST','CRESOURCE','CTCSHOP')
IN=I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CShopDef.h')
put('00774100',D('STLP_VECTOR_COPY_OUTOFLINE')+B+D('CTCSHOP_WANTED')+IN+I('engine/CTCShop.h','engine/CDefClassBase_GetSubDef.h')+'''std::vector<long> CTCShop::GetWantedItemsList() const
{
    std::vector<long> wanted;
    CDefPointer<const CShopDef> shopDef;
    bool noShopDef = ParentThing->GetPBaseDef().IsNull() || !ParentThing->GetPBaseDef()->GetSubDef(&shopDef);
    if (noShopDef)
        return wanted;
    for (std::map<long, CShopItem>::const_iterator it = Stock.begin(); it != Stock.end(); ++it)
        if (it->second.PriceMultiplier > shopDef->MinPriceMultiplierForItemToBeWanted)
            wanted.push_back(it->first);
    return wanted;
}
''')
put('00772250',D('CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CSTOCKITEMDEF','CSHOPITEMDEF','CINVENTORYITEMDEF_STATGETTYPENAME','CLOTHING_DEFS')+B+IN+I('engine/CStockItemDef.h','engine/CInventoryItemDef.h','engine/CTCShop.h','engine/CGameDefinitionManager.h','engine/CDefClassBase_GetSubDef.h')+'''const CShopItem* CTCShop::FindDefaultStockItem(long defIndex) const
{
    CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(defIndex);
    CDefPointer<const CStockItemDef> stockDef;
    CDefPointer<const CInventoryItemDef> itemDef;
    CDefPointer<const CShopDef> shopDef;
    if (def->GetSubDef(&stockDef) && def->GetSubDef(&itemDef) && ParentThing->PeekBaseDef().GetSubDef(&shopDef)) {
        for (std::vector<CShopItemDef>::const_iterator it = shopDef->DefaultStock.begin(); it != shopDef->DefaultStock.end(); ++it)
            if (it->Type == defIndex)
                return &it->Item;
        for (std::vector<CShopItemDef>::const_iterator it2 = shopDef->StockCategoryDefaults.begin(); it2 != shopDef->StockCategoryDefaults.end(); ++it2)
            if (it2->Type == itemDef->InventoryCategory)
                return &it2->Item;
    }
    return 0;
}
''')
put('00773950',D('CTHING_GETTC_EXPANDED','CCLASS','CINTELLIGENTPOINTER','CINTELLIGENTPOINTER_COMPARE_NULL_INT','IS_THING_ALIVE','CTHING_STATEACCESS','CTHING_ISDEAD_DIRECT','CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','C3DVECTOR','C3DVECTOR_PACKED','CTCVILLAGE','CTCVILLAGE_ISWORKTIME')+B+IN+I('engine/CThingCreatureBase.h','engine/ThingAlive.h','engine/CTCShop.h','engine/CTCVillageMember.h','engine/CTCVillage.h','engine/CDefClassBase_GetSubDef.h')+'''bool CTCShop::IsOpeningHours() const
{
    if (!IS_THING_ALIVE(PShopKeeper))
        return false;
    CDefPointer<const CShopDef> shopDef;
    bool alwaysOpen = !ParentThing->GetPBaseDef().IsNull() && ParentThing->GetPBaseDef()->GetSubDef(&shopDef) && shopDef->AlwaysOpen;
    if (alwaysOpen)
        return true;
    CTCVillageMember* ptc_member;
    if (PShopKeeper->GetTC(&ptc_member)) {
        if (CTCVillage* village = ptc_member->GetPVillage())
            return village->IsWorkTime();
    }
    return true;
}
''')
s=head('00774c60'); s=s.replace('#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE\n',D('CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CSHOPDEF_STATGETTYPENAME_INLINE','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY')+'#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE\n',1); open(g('00774c60'),'w').write(s)
