import os
exec(open(os.environ['L']+'/gsd/w1.py').read().split("put('00774100'")[0])
s94=head('0094c050'); DD=''.join(l+'\n' for l in s94.splitlines() if l.startswith('#define') and 'NCREATUREAI' not in l and 'CTCPHYSICS' not in l and 'MESSAGEEVENT' not in l and 'IS_THING' not in l and 'SQUAREDMAG' not in l and 'MAINGAME' not in l and 'MOVETOPOS' not in l and 'VECTORMAP' not in l)
X=[l for l in s94.splitlines() if l.startswith('#include') and not any(k in l for k in('CMessageEvent','NCreatureAI','ThingAlive','SellToBuyer','CreatureInteraction','CTCPhysicsBase','CMainGame','CTCShop.h'))]
put('0094bb20',D('CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CTCSHOPKEEPER_ACQUIRE')+DD+'\n'.join(X)+'\n#include "engine/CTCShop.h"\n#include "engine/GFRandom.h"\n#include "engine/EAIAction.h"\n#include "engine/EMovementType.h"\n'+'''
struct CAIStateGroup_MinionHawkingFromStall : CAIStateGroup_WorkBase<CAIStateGroupBase> {
    long NextHawkFrame;                                 // +0x14 (descriptive)
    CIntelligentPointer<CThingCreatureBase> Customer;   // +0x18 (Ego_r.pdb)
    virtual void Update();
};

void CAIStateGroup_MinionHawkingFromStall::Update()
{
    CTCShopKeeper* keeper;
    GetCreature().GetTC(&keeper);
    CThing& shop_thing = keeper->GetShopTC()->GetParentThing();
    CDefPointer<const CShopDef> shop_def;
    shop_thing.PeekBaseDef().GetSubDef(&shop_def);
    unsigned long phrase = shop_def->InitialHawkingPhrase;
    bool reached;
    if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, Customer, 1.5f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) == 2) {
        AIAction_SpeakAISpeechToTarget((EAIActionRepeat)1, &GetCreature(), Customer, phrase, false, 0x93);
        keeper->AcquireNewCustomer();
    }
    NextHawkFrame = GetWorld().GetFrame() + GFRandom(75, GetPWorldSeed()) + 75;
    Terminate();
}
''')
put('008a1360',D('NSCRIPT','CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY','CSTOCKITEMDEF','CTHING_GETTC_EXPANDED')+B.replace('#define FABLE_RETAIL_CTCSHOP\n','')+I('engine/CGameScriptInterface.h','engine/CCountedPointer.h','engine/CScriptThing.h')+IN+I('engine/CStockItemDef.h','engine/CTCOwnedEntity.h','engine/CDefClassBase_GetSubDef.h')+'''
long CGameScriptInterface::GetStealDuration(const CScriptThing& thing) const
{
    CThing* p_thing = thing.GetPThing();
    const CTCOwnedEntity* owned_entity;
    if (p_thing && p_thing->PeekTC(&owned_entity)) {
        if (owned_entity->GetPOwner()) {
            CDefPointer<const CThingBaseDef> owner_def = owned_entity->GetPOwner()->GetPBaseDef();
            CDefPointer<const CShopDef> shop_def;
            if (!owner_def.IsNull() && owner_def->GetSubDef(&shop_def)) {
                float min_time = shop_def->MinTimeToSteal;
                float max_time = shop_def->MaxTimeToSteal;
                float max_price = shop_def->MaxPriceToDisplay;
                CDefPointer<const CStockItemDef> stock_def;
                if (!p_thing->GetPBaseDef().IsNull() && p_thing->GetPBaseDef()->GetSubDef(&stock_def)) {
                    float price = (float)stock_def->DefaultPrice;
                    if (price > max_price)
                        return (long)max_time;
                    return (long)((max_time - min_time) / max_price * price + min_time);
                }
            }
        }
    }
    return 2;
}
''')
