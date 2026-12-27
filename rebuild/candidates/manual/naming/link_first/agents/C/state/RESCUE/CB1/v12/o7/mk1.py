import os
O=os.environ['L']+'/v12/o7/src/'
def w(a,leaf,desc,sw,inc,body,n):
    slot=n
    t=f"""// {desc}
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, slot {slot} of the class table 0x01260F0C (its one reference). Name: Ego_r.pdb and FableWin.pdb.
"""
    for s in sw: t+='#define '+s+'\n'
    for i in inc: t+=f'#include "{i}"\n'
    open(O+a+'.cpp','w').write(t+'\n'+body.strip()+'\n')
B=['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CTCBASE','FABLE_RETAIL_CTHING','FABLE_RETAIL_CTHING_GETTC_EXPANDED']
I=['engine/CGameScriptInterface.h','engine/CCountedPointer.h','engine/CScriptThing.h','engine/CThing.h']
def tc(a,name,sig,leafsig,slot,desc,cls,var,act,sw=[],inc=[],ret='void',peek=False,els=None,key=''):
    c='const ' if peek else ''
    body=f"""{ret} CGameScriptInterface::{name}({sig}) const
{{
    if (thing.IsAlive()) {{
        {c}CThing* p = thing.GetPThing();
        {c}{cls}* {var};
        if (p->{'PeekTC' if peek else 'GetTC'}({key}&{var}))
{act}
    }}
{'    return '+els+';'+chr(10) if els else ''}}}"""
    w(a,f'?{name}@CGameScriptInterface@@{leafsig}',f'CGameScriptInterface::{name}({sig}) const -- {desc}',B+sw,I+inc+['engine/'+cls+'.h'],body,slot)
S='const CScriptThing& thing'
tc('0089bcd0','SetFireToThing',S,'UBEXABVCScriptThing@@@Z',582,'set the thing on fire','CTCFlammable','flammable','            flammable->SetOnFire();',['FABLE_RETAIL_CTCFLAMMABLE_UNIT'][:0])
tc('0089bd90','IsThingOnFire',S,'UBE_NABVCScriptThing@@@Z',584,'whether the thing burns','CTCFlammable','flammable','            return flammable->IsOnFire();',ret='bool',peek=True,els='false')
tc('0089dc70','EntityGiveGold',S+', long amount','UBEXABVCScriptThing@@J@Z',520,'add gold to the thing\'s gold component','CTCGold','gold','            gold->AddGold(amount);',['FABLE_RETAIL_CTCGOLD_ADDGOLD'])
tc('0089dd30','EntityGetBossPhase',S,'UBEJABVCScriptThing@@@Z',522,'the phase of a boss, 0 for any other thing','CTCBoss','boss','            return boss->GetBossPhase();',inc=['engine/C3DVector.h'],ret='long',els='0')
tc('0089df10','SetLightColour',S+', const CRGBColour& colour','UBEXABVCScriptThing@@ABVCRGBColour@@@Z',545,'set the colour of a light that is overridden','CTCLight','light','            if (light->IsOverridden())\n                light->SetColour(colour);',['FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CLIGHTDEF','FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27','FABLE_RETAIL_CTCLIGHT_ISOVERRIDDEN'],['fable_string.h','engine/ETCInterfaceType.h','engine/C3DVector.h'],key='TCI_LIGHT, ')
tc('0089d970','EntityResetForceToLookAt',S,'UBEXABVCScriptThing@@@Z',501,'the thing looks where it likes again','CTCTargetingBase','targeting','        {\n            targeting->SetPScriptOverrideInterestingThing(0);\n            targeting->SetScriptOverrideIgnoreEverything(false);\n        }',['FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE'])
tc('008985a0','IsReportedOrUnreportedCrimeKnown',S,'UBE_NABVCScriptThing@@@Z',136,'whether the village knows of a crime','CTCVillage','village','            return village->IsReportedOrUnreportedCrimeKnown();',['FABLE_RETAIL_CTCVILLAGE','FABLE_RETAIL_CTCVILLAGE_TCI','FABLE_RETAIL_CTCVILLAGE_ISREPORTEDORUNREPORTEDCRIMEKNOWN'],ret='bool',els='false')
tc('008a1890','SetTavernTableAvailableForUse',S+', bool available','UBEXABVCScriptThing@@_N@Z',743,'let the villagers use the tavern table or not','CTCTavernTable','table','            if (table)\n                table->SetAvailableForUse(available);',['FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT','FABLE_RETAIL_CTCTAVERNTABLE_SETAVAILABLEFORUSE'])
w('00890710','?AddPersonToConversation@CGameScriptInterface@@UBEXJABVCScriptThing@@@Z','CGameScriptInterface::AddPersonToConversation(long, const CScriptThing&) const -- one more thing takes part in a conversation',['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CWORLD','FABLE_RETAIL_CWORLD_SCRIPTCONVERSATIONMANAGER','FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ADDPERSONTOCONVERSATION'],I[:3]+['engine/CWorld.h','engine/CScriptConversationManager.h'],"""void CGameScriptInterface::AddPersonToConversation(long conversation, const CScriptThing& thing) const
{
    if (thing.IsAlive())
        World->GetScriptConversationManager().AddPersonToConversation(conversation, *thing.GetPThing());
}""",365)
