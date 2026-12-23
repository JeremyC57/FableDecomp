import os; exec(open(os.environ['L']+'/gsd/base.py').read())
V=os.environ['L']+'/view/rebuild/include/engine/CTCStockItem.h'; s=open(V).read()
if 'CTCSTOCKITEM_GETSELLERSBANTER' not in s:
    o='#ifdef FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30\n'; assert s.count(o)==1
    s=s.replace(o,'''#ifdef FABLE_RETAIL_CTCSTOCKITEM_GETSELLERSBANTER
    // Opt-in (ED2, 2026-12-23, row 0x007F4F40): Ego_r.pdb ?GetSellersBanter@CTCStockItem@@QAEKXZ. Declaration only.
    unsigned long GetSellersBanter();                                    // 0x007F4F40
#endif
'''+o,1); open(V,'w').write(s)
Q=D('CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CSTOCKITEMDEF','CDEFPOINTER_SETDYNAMICCAST_REREAD','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','BASE_OBJECT','CTCBASE','DEF_CLASS_BASE','CTHING','CCHARSTRING','CDEFSTRINGTABLE','STLP_LIST','CDEFINITIONMANAGER','CGAMEDEFINITIONMANAGER','CRESOURCELIST','CRESOURCE','CTCSTOCKITEM')
Z=I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CStockItemDef.h','engine/CTCStockItem.h','engine/CDefClassBase_GetSubDef.h')
put('007f4e80',Q+D('CTCSTOCKITEM_HP31_DECLS')+Z+'''
void CTCStockItem::OnCreate()
{
    if (!Initialised) {
        CDefPointer<const CStockItemDef> stock_def;
        GetParentThing().PeekBaseDef().GetSubDef(&stock_def);
        Price = stock_def->DefaultPrice;
        Stealable = stock_def->DefaultIsStealable;
        Initialised = true;
    }
}
''')
for a,d,n,m in(('007f4f40','CTCSTOCKITEM_GETSELLERSBANTER','GetSellersBanter','SellersBanter'),('007f4f80','BUY_FROM_SELLER_UPDATE_PASS30','GetBuyersPhrase','BuyersPhrase')):
    put(a,Q+D(d)+Z+'''
unsigned long CTCStockItem::%s()
{
    CDefPointer<const CStockItemDef> stock_def;
    GetParentThing().PeekBaseDef().GetSubDef(&stock_def);
    return stock_def->%s;
}
'''%(n,m))
