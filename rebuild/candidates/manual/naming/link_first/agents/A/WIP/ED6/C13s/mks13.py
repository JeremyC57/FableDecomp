# trial sources of C_USED_13 (run only after restore.sh)
import os,re
W=os.environ['W']+'/'; P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}
src=lambda a: open(W+P[a],encoding='latin1',newline='').read().replace('\r\n','\n')
def put(n,s): open('w/T13/s13/%s.cpp'%n,'w',encoding='latin1',newline='').write(s)
def one(s,a,b,c=1):
    assert s.count(a)==c,(s.count(a),a[:80]); return s.replace(a,b)
# A: 0056f03d with its three callers
s=src('0056f497'); home=src('0056f03d')
i=s.index('\n#pragma auto_inline(off)')+1
body=home[home.index('void CTCInventoryExperience::ResetExperienceSpendValues()\n{'):].rstrip()+'\n'
head=home[:home.index('#pragma optimize("s", on)')]
cls=s[s.index('\nnamespace NInventory {')+1:i]
m=''.join('\nvoid CTCInventoryExperience::%s()\n{\n    ResetExperienceSpendValues();\n    CTCInventoryBase::%s();\n}\n'%(f,f) for f in('ProcessInventoryInputLeft','ProcessInventoryInputRight','ProcessButtonYReleased'))
put('0056f03d',head+'#pragma optimize("s", on)\n'+cls+body+m)
# B: 00749810 with the class of 00749a70's virtual functions
s=src('00749810'); open('w/T13/v/00749810h.cpp','w').write(one(s,'#define FABLE_RETAIL_HEARING\n','#define FABLE_RETAIL_HEARING\n#define FABLE_RETAIL_CTCNOISE_VSLOTS\n'))
# C: 00d258c0 in the class of 00d259a0
s=src('00d259a0'); h=src('00d258c0'); i=s.index('void NScript::CQ_DragonBossFightScript::SetDragonState'); j=s.index('void NScript::CQ_DragonBossFightScript::CDragon::OnPredicateFail')
b=h[h.index('void CQ_DragonBossFightScript::SetDragonState(EDragonState state)\n{'):].rstrip(); b=b[:b.rindex('}')].rstrip()+'\n'
for x,y in (('DRAGON_HIGH_HEALTH','DS_HEALTH_HIGH'),('DRAGON_MEDIUM_HEALTH','DS_HEALTH_MEDIUM'),('DRAGON_VERY_LOW_HEALTH','DS_HEALTH_VERY_LOW'),('DRAGON_LOW_HEALTH','DS_HEALTH_LOW')): b=b.replace(x,y)
b=b.replace('void CQ_Dragon','void NScript::CQ_Dragon'); b=b.replace('(state == DS','(DragonState == DS'); put('00d258c0',h[:h.index('#define FABLE_RETAIL_CDEFSTRINGTABLE')]+s[s.index('#define'):i]+b+s[j:])
# D: 00e1a800 from the class of 00e1da40
s=src('00e1da40'); put('00e1a800',one(s,'inline CScriptThing::~CScriptThing() {}','inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }\ninline CScriptThing::~CScriptThing() {}'))
# E: Transfer with the inline base constructors
s=src('00f2d6e0'); put('00f2d6e0',one(s,'#define FABLE_RETAIL_DEF_CLASS_BASE\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS\n#define FABLE_RETAIL_CVECTORMAP_CTOR\n'))
# F: the growth function with Fable.exe's body, pick-any
for a in ('0075bc40','00971530'):
    s=src(a); i=s.index('#include <stddef.h>'); j=s.index('class CThing;\n',i); k=s.index('#pragma auto_inline(on)\n',j)+len('#pragma auto_inline(on)\n'); c=s.index('// Same-TU body (not graded)')
    assert j<c<k
    for v,d in (('',''),('b','#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE\n')):
        open('w/T13/v/%s%s.cpp'%(a,v or 'a'),'w',encoding='latin1',newline='').write(s[:i]+d+'#include "stlport/fable_containers.h"\n'+s[j:c]+'template void std::vector<CThing*>::_M_insert_overflow(CThing**, CThing* const&, const std::__true_type&, unsigned int, bool);\n'+s[k:])
# G
s=src('009945e0'); i=s.index('class CRGBColour {'); j=s.index('CRGBColour CDataInputStream::ReadColour()'); s=s[:i]+'#include "engine/CRGBColour.h"\n\n'+s[j:]; put('009945e0',one(s,'    CRGBColour colour;\n','    CRGBColour colour;\n    colour.A = colour.R = colour.G = colour.B = 0;\n'))
# H
s=src('005f4c8f'); put('005f4c8f',re.sub(r'#pragma auto_inline\((off|on)\)[^\n]*\n','',s))
h=src('005a30a1').rstrip()+'\n'; s=src('005a4cdd'); i=s.index('void CTCInventoryTrade::ConstructActualSellInventoryPC()'); d=[l for l in s[:i].split('\n') if l.startswith('namespace { extern') or 'GFIntToWideString(long' in l and not l.startswith('//')]; print(d)
h=one(h,'#define FABLE_RETAIL_CTCINVENTORYTRADE\n','#define FABLE_RETAIL_CTCINVENTORYTRADE\n#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29   // ResetInventoryTradeItems 0x0059D9AD\n')
put('005a30a1',h+'\n'+'\n'.join(d)+'\n\n'+s[i:])
