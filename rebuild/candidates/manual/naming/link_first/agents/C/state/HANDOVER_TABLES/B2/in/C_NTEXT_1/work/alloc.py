import re
D='#define FABLE_RETAIL_'
R={'004d4759':('CTCBoastingCrowdControl','007837c0','0x20',['CTCBASE','CINTELLIGENTPOINTER','CQUESTMANAGER'],[]),
'004d8942':('CTCCombatLeader','004d4eef','0x14',['CTCBASE'],[]),
'004daf4b':('CTCCreatedEntity','004d7de2','0x14',['CTCBASE','CINTELLIGENTPOINTER'],['engine/CThing.h']),
'004d4a99':('CTCDivineWrath','0078ecd0','0xc8',['CTCBASE','CINTELLIGENTPOINTER'],['engine/CThing.h']),
'004d4b12':('CTCForcePushed','00798570','0x50',['CTCBASE','CINTELLIGENTPOINTER','DEF_CLASS_BASE'],['engine/CThing.h','engine/CDefClassBase.h']),
'004dc821':('CTCInterestingToVillagers','004db0ca','0x10',['CTCBASE','DEF_CLASS_BASE'],[]),
'004d5896':('CTCMultiStrike','007cd390','0x58',['CTCBASE','DEF_CLASS_BASE','CINTELLIGENTPOINTER','CTCMULTISTRIKE_ORIGINAL_DECLARATIONS_PASS22','CTCMULTISTRIKE_MEMBERS'],[]),
'004d5aaa':('CTCTavernGameCardBlackjack','007db280','0x378',['CTCBASE','DEF_CLASS_BASE','CCHARSTRING','CWIDESTRING','CTCTAVERNGAME','C3DVECTOR_PACKED','BLACKJACK_DEAL_PASS23','CTCTAVERNGAMECARDBLACKJACK_ALLOC','CINTELLIGENTPOINTER'],['fable_string.h','engine/CThing.h']),
'004db124':('CTCTavernTankard','004d8b3c','0x3c',['CTCBASE','CINTELLIGENTPOINTER'],['engine/CThing.h']),
'004d4acc':('CTCUnholyPower','007941d0','0xd0',['CTCBASE','CINTELLIGENTPOINTER','CTHING_GETTC_EXPANDED','CTCUNHOLYPOWER_CANCELFORCUTSCENE'],['engine/CThing.h'])}
import os
for r,(c,k,z,sw,inc) in R.items():
    t='''// %s::Alloc(CThing& thing) -- the registry factory: a new %s for `thing`, returned as its CTCBase
// Leaf: ?Alloc@%s@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: Ego_r.pdb and FableWin.pdb (public static __fastcall). Class: engine/%s.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes: operator new(%s) 0x00BFEA1A, null-checked, then the constructor 0x%s.
%s%s#include "engine/%s.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL %s::Alloc(CThing& thing)
{
    return new %s(thing);
}
'''%(c,c,c,c,r.upper(),32 if int(z,16)>127 else 29,z,k.upper(),''.join(D+x+'\n' for x in sw),''.join('#include "%s"\n'%x for x in ['engine/ETCInterfaceType.h']+inc),c,c,c)
    open('v/%s.cpp'%r,'w').write(t)
open('v/004d805c.cpp','w').write('''// CChestDef::Alloc() -- the definition factory: a new CChestDef
// Leaf: ?Alloc@CChestDef@@SIPAVCDefClassBase@@XZ
// Name: Ego_r.pdb and FableWin.pdb (public static __fastcall). Class: engine/CChestDef.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D805C, 22 bytes: operator new(0x3c) 0x00BFEA1A, null-checked, then a jump to the constructor 0x004D3826.
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHESTDEF_ALLOC
#include "engine/CChestDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CChestDef::Alloc()
{
    return new CChestDef;
}
''')
