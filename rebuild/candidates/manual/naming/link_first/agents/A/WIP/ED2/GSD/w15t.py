import os; exec(open(os.environ['L']+'/gsd/base.py').read())
put('007744a0',D('CCHARSTRING','CCLASS','DEF_CLASS_BASE','CDEFSTRINGTABLE','CRESOURCELIST','CRESOURCE','CDEFINITIONMANAGER','CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY','CDEFPOINTER_SETDYNAMICCAST_REREAD','CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY','CDEFCLASSBASE_GETSUBDEF_NOINLINE','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CGAMEDEFINITIONMANAGER','CTCBASE','CTHING','CINTELLIGENTPOINTER','CWORLD','CTCSHOP','CDEFCLASSBASE_GETSUBDEF_BODY','STLP_MAP','STLP_MAP_INDEX_DECL_ONLY','CSHOPITEMDEF','CSHOPDEF_STATGETTYPENAME_INLINE','CGAMETIMEMANAGER')+I('stlport/fable_containers.h','fable_string.h','engine/CThing.h','engine/CTCBase.h','engine/CIntelligentPointer.h','engine/CWorld.h','engine/CDefPointer.h','engine/CDefClassBase.h','engine/CDefinitionManager.h','engine/CGameDefinitionManager.h','engine/CThingBaseDef.h','engine/CShopItemDef.h','engine/CTCShop.h','engine/CGameTimeManager.h','engine/CShopDef.h','stlport/fable_algorithm.h')+'''
CTCShop::CTCShop(CThing& thing)
    : CTCBase(thing), StockState(STOCKED_NO), SpecialItem(-1), DaysSinceSpecialItemPlaced(0), GoldDonated(0), StallLike(false),
      Alarm(0)
{
    CDefPointer<const CThingBaseDef> thing_def;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &thing_def);
    CDefPointer<const CShopDef> shop_def;
    if (thing_def->GetSubDef(&shop_def)) {
        shop_def->Test();
        for (std::vector<CShopItemDef>::const_iterator it = shop_def->DefaultStock.begin(); it != shop_def->DefaultStock.end(); ++it) {
            CShopItem& item = Stock[it->Type];
            item = it->Item;
            item.Quantity = std::max(item.Quantity, item.MaxStock);
        }
    }
    DayLastChecked = GetWorld().PeekGameTimeManager().GetDayCount() - 30;
}
''')
