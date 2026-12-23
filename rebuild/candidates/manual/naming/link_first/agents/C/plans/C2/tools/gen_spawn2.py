# group P4: spawned member functions take CScriptThing by value (member-pointer parameter type only, as NF458/NF464 did in 00D16DC0), and the shared CSpawnedFunc1 in 00E0E2E0
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];D=inp();o=[];M=[];calls=[];hand=[]
def E(a,old,new,c=1):o.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
def R(a,pat,new,c=1):o.append({'file':rel(a),'row':a,'re':pat,'new':new,'count':c})
for a,f in(('00d167c0','WatchForHostage1Killed'),('00d16bb0','WatchForHostage2Killed')):
    R(a,r'^    void %s\(CScriptThingRuntime thing\);'%f,'    void %s(CScriptThing thing);'%f)
    R(a,r'^typedef void \(CQ_BountyHuntScript::\*SpawnedScriptCallback\)\(CScriptThingRuntime\);','typedef void (CQ_BountyHuntScript::*SpawnedScriptCallback)(CScriptThing);')
    R(a,r'^struct CScriptThingRuntime \{','class CScriptThing;                                  // the retail by-value parameter type (only named here; both PDBs)\nstruct CScriptThingRuntime {')
a='00f081e0'
R(a,r'^    void WatchForBanditSpeechMarkers\(CScriptThingParam (\w+)\);',r'    void WatchForBanditSpeechMarkers(CScriptThing \1);')
R(a,r'new CSpawnedFunc1<([\w:]*CQ_AmbushTradersScript), CScriptThingParam>',r'new CSpawnedFunc1<\1, CScriptThing>')
a='00e0e2e0'
# the row's copy constructor of CScriptThing is inline, so the header template would put a wrong SuspendableProcess copy into the object: the row's own model becomes the template, body-less
R(a,r'^struct CSpawnedFunc1 : CSpawnedFuncBase \{','template <class T, class P1> struct CSpawnedFunc1 : CSpawnedFuncBase {')
R(a,r'^(    ParentClass->AddSpawnedFunction\()new CSpawnedFunc1\(',r'\1new CSpawnedFunc1<NScript::CQ_UndeadRisingScript, CScriptThing>(')
for a,loc,cl in(('00d16dc0','CSpawnedFuncBounty','CQ_BountyHuntScript'),('00f08a30','CSpawnedFuncAmbush','CQ_AmbushTradersScript'),('00f08c30','CSpawnedFuncAmbush','CQ_AmbushTradersScript')):
    R(a,r'^struct %s;'%loc,'template <class T, class P1> struct CSpawnedFunc1;\nnamespace NScript { class %s; }\ntypedef CSpawnedFunc1<NScript::%s, CScriptThing> %s;   // the retail instantiation; short name used below'%(cl,cl,loc))
    R(a,r'^struct %s : CSpawnedFuncBase \{'%loc,'template <class T, class P1> struct CSpawnedFunc1 : CSpawnedFuncBase {')
    R(a,r'^    %s\(const CCharString& name'%loc,'    CSpawnedFunc1(const CCharString& name')
    if loc[-1]=='h':
        R(a,r'^#include "engine/CSpawnedFunc1.h"[^\n]*\n','');R(a,r'^FABLE_SPAWNEDFUNC_INLINE %s::%s\('%(loc,loc),'template <class T, class P1> FABLE_FORCEINLINE CSpawnedFunc1<T, P1>::CSpawnedFunc1(')
    else:R(a,r'^%s::%s\('%(loc,loc),'template <class T, class P1> CSpawnedFunc1<T, P1>::CSpawnedFunc1(')
for i in(61,62,147,88,89,60,63,145,148):
    d=D[i];calls.append((d['addr'],d['landed'],d['rows'].split()));M.append(('-',d['used'],d['landed']))
B=bindings();old='??_7CSpawnedFunc1@@6B@';new='??_7?$CSpawnedFunc1@VCQ_UndeadRisingScript@NScript@@VCScriptThing@@@@6B@'
print(old,B.get(old),new,B.get(new));M.append(('-',old,new));hand.append(('00e0e2e0',old,new,'012e0088'))
old='??_7?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@UCScriptThingParam@@@@6B@';new=old.replace('UCScriptThingParam','VCScriptThing');print(B.get(old),B.get(new));M.append(('-',old,new));hand.append(('00f081e0',old,new,'012f7ebc'))
for a,old,cl,v in(('00d16dc0','??_7CSpawnedFuncBounty@@6B@','CQ_BountyHuntScript','012ca5e0'),('00f08a30','??_7CSpawnedFuncAmbush@@6B@','CQ_AmbushTradersScript','012f7ebc'),('00f08c30','??_7CSpawnedFuncAmbush@@6B@','CQ_AmbushTradersScript','012f7ebc')):
    new='??_7?$CSpawnedFunc1@V%s@NScript@@VCScriptThing@@@@6B@'%cl;M.append(('-',old,new));hand.append((a,old,new,v))
    l=re.search('CSpawnedFunc(Bounty|Ambush)',old).group(0);old='?Add@%s@NScript@@QAEXPAU%s@@ABVCCharString@@@Z'%(cl,l);new='?Add@%s@NScript@@QAEXPAU?$CSpawnedFunc1@V%s@NScript@@VCScriptThing@@@@ABVCCharString@@@Z'%(cl,cl);M.append(('-',old,new));hand.append((a,old,new,'00cb7e50'))
kit('P4',[],calls,hand);json.dump(M,open(ME+'/tmp/P4.names.json','w'))
with open(ME+'/edits/P4.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
