import os; exec(open(os.environ['L']+'/gsd/base.py').read())
V=os.environ['L']+'/view/rebuild/include/engine/'; p=V+'CTCBuyableHouse.h'; s=open(p).read()
if 'GETVALUEOFTROPHIES' not in s:
    o='#ifdef FABLE_RETAIL_CTCBUYABLEHOUSE_COLLECTABLERENT\n'; assert s.count(o)==1
    s=s.replace(o,'''#ifdef FABLE_RETAIL_CTCBUYABLEHOUSE_GETVALUEOFTROPHIES
    // Opt-in (ED2, 2026-12-23): Ego_r.pdb ?GetValueOfTrophies@CTCBuyableHouse@@QBEJXZ, out of line. Declaration only.
public:
    long GetValueOfTrophies() const;                                     // 0x006BFFD0
#endif
'''+o,1); open(p,'w').write(s)
Q=D('CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CSTOCKITEMDEF','CDEFPOINTER_SETDYNAMICCAST_REREAD','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','BASE_OBJECT','CTCBASE','DEF_CLASS_BASE','CTHING','CTHING_GETTC_EXPANDED','CCHARSTRING','CDEFSTRINGTABLE','STLP_LIST','CDEFINITIONMANAGER','CGAMEDEFINITIONMANAGER','CRESOURCELIST','CRESOURCE','CINTELLIGENTPOINTER','CINTELLIGENTPOINTER_COMPARE_NULL_INT','IS_THING_ALIVE','CTHING_STATEACCESS','CTHING_ISDEAD_DIRECT','CTCTHINGOWNER')
put('00773e10',Q+D('CTCSHOP','CTCSHOP_STOCKSTATE')+I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/ThingAlive.h','engine/CStockItemDef.h','engine/CTCThingOwner.h','engine/CTCShop.h','engine/CDefClassBase_GetSubDef.h')+'''
void CTCShop::RemoveStockItemsFromShop()
{
    CTCThingOwner* tc_thing_owner;
    if (ParentThing->GetTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = objects.begin(); it != objects.end(); ++it) {
            CDefPointer<const CStockItemDef> stock_def;
            if (IS_THING_ALIVE(*it) && (*it)->PeekBaseDef().GetSubDef(&stock_def))
                (*it)->Kill(true);
        }
    }
    SetStockState(STOCKED_NO);
}
''')
put('006bffd0',Q+D('WALLMOUNT_PERFORM_PASS30','CTCBUYABLEHOUSE','CTCBUYABLEHOUSE_GETVALUEOFTROPHIES')+I('stlport/fable_containers.h','engine/CThing.h','engine/CThingBaseDef.h','engine/ThingAlive.h','engine/CStockItemDef.h','engine/CTCThingOwner.h','engine/CTCWallMount.h','engine/CTCBuyableHouse.h','engine/CDefClassBase_GetSubDef.h')+'''
long CTCBuyableHouse::GetValueOfTrophies() const
{
    long value = 0;
    const CTCThingOwner* tc_thing_owner;
    if (ParentThing->PeekTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = objects.begin(); it != objects.end(); ++it) {
            const CTCWallMount* wall_mount;
            if (IS_THING_ALIVE(*it) && (*it)->PeekTC(&wall_mount)) {
                const CThing* trophy = wall_mount->PeekObjectAttached();
                if (IS_THING_ALIVE(trophy)) {
                    CDefPointer<const CStockItemDef> stock_def;
                    if (wall_mount->PeekObjectAttached()->GetPBaseDef()->GetSubDef(&stock_def))
                        value += stock_def->DefaultPrice;
                    else
                        value += 50;
                }
            }
        }
    }
    return value;
}
''')
s=head('00927f30'); i=s.index('#ifdef _MSC_VER\n#pragma optimize("s",on)\n#pragma optimize("y",off)'); j=s.index('void CAIStateGroup_SetupWares::Update()'); s=s[:i]+s[j:]
k=re.search(r'^#define',s,re.M).start(); s=s[:k]+D('CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY')+s[k:]; open(g('00927f30'),'w').write(s)
