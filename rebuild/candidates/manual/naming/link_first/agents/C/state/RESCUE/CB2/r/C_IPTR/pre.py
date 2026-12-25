"""pre.py : for the COMPILE rows of report.tsv, writes hand/ROW.cpp = HEAD's text without the local copies of the item classes (and what they need); the shared headers come instead. Lists what it removed."""
import re,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/C_IPTR'; G=S+'/wt_cb2_h/rebuild/include/engine/'
import subprocess
TF=subprocess.run(['grep','-rlE','TCI_HERO *=',G],capture_output=True,text=True).stdout.split()
rows=sys.argv[1:] or [l.split('\t')[0] for l in open(R+'/report.tsv') if l.split('\t')[1]=='COMPILE']
HD={'CBaseObject':'BASE_OBJECT','CThing':'BASE_OBJECT CTHING CTCBASE CTHING_GETTC_EXPANDED','CTCBase':'CTCBASE'}
P='BASE_OBJECT CTHING CTCBASE CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT '
HD.update(CThingPhysical=P,CThingGameObject=P,CThingObject=P+'CTHINGOBJECT',CThingBuilding=P+'CTHINGBUILDING',CThingCreatureBase=P+'CTHINGCREATUREBASE CCOUNTEDPOINTER CDEFPOINTER',
 CThingAICreature=P+'CTHINGCREATUREBASE CTHINGAICREATURE CCOUNTEDPOINTER',CThingPlayerCreature=P+'CTHINGCREATUREBASE CTHINGPLAYERCREATURE CCOUNTEDPOINTER',CThingSoundEmitter=P+'CTHINGSOUNDEMITTER')
TCI={}
for m in re.finditer(r'\b(TCI_\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)',open(G+'fable_tci.txt').read() if os.path.exists(G+'fable_tci.txt') else '\n'.join(open(q).read() for q in TF)): TCI.setdefault(int(m[2],0),m[1])
STR=('CCharString','CCharStringData'); ORD=['CBaseObject','CTCBase','CThing','CThingPhysical','CThingGameObject','CThingObject','CThingBuilding','CThingSoundEmitter','CThingCreatureBase','CThingAICreature','CThingPlayerCreature']
def span(t,i):
    d=1
    while d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
    m=re.match(r'\s*;[ \t]*(//[^\n]*)?\n?',t[i:]); return i+(m.end() if m else 0)
for a in rows:
    f=S+'/lanes/CB2/r/C_IPFAM/head/%s.cpp'%a; t=open(f,errors='replace').read(); gone=[]; sup=[]
    for n in ORD+list(STR)+['CIVCountedPointeeBase','CCountedPointerInfo']:
        while 1:
            m=re.search(r'(?m)^[ \t]*(?:struct|class)\s+(?:__declspec\(\w+\)\s*)?%s\s*(:[^{;]*)?(//[^\n]*\n\s*)?\{'%n,t)
            if not m: break
            t=t[:m.start()]+('' if gone else '@@INC@@\n')+t[span(t,m.end()):]; gone.append(n)
    if not gone and a not in {l.split('\t')[0] for l in open(R+'/post.tsv')}: print(a,'nothing removed'); continue
    if not gone: t='@@INC@@\n'.join([t[:(k:=t.index('#'))],t[k:]]) if '#' in t else '@@INC@@\n'+t
    t=re.sub(r'(?m)^[ \t]*enum\s+ETCInterfaceType\s*\{\s*\}\s*;[^\n]*\n','',t) if any(g.startswith('CT') for g in gone) else t
    need=[n for n in ORD if n in gone]; d=[]
    for n in need:
        for q in HD[n].split():
            if q not in d and '#define FABLE_RETAIL_%s\n'%q not in t: d.append(q)
    inc=''.join('#include "engine/%s.h"\n'%n for n in need if n!='CBaseObject' and 'engine/%s.h"'%n not in t and os.path.exists(G+n+'.h'))
    if any(s in gone for s in STR) and 'fable_string.h' not in t: d.append('CCHARSTRING'); inc='#include "fable_string.h"\n'+inc
    if 'CIVCountedPointeeBase' in gone and 'CCountedPointer.h' not in t: d.append('CCOUNTEDPOINTER'); inc='#include "engine/CCountedPointer.h"\n'+inc
    if 'fable_containers.h' not in t: inc='#include "stlport/fable_containers.h"\n'+inc if 'namespace std' not in t else inc
    k=t.index('@@INC@@\n')   # the includes stand where the first of them stood; when the row needs a type of them earlier, before its first own include
    z=t[:k]
    t=z+inc+t[k+8:]
    i=re.search(r'(?m)^(?!//)',t).start(); m=re.match(r'\s*#include "(fable_compiler|rebuild_abi)\.h"[^\n]*\n',t[i:]); i+=m.end() if m else 0
    t=t[:i]+''.join('#define FABLE_RETAIL_%s\n'%q for q in d)+t[i:]
    t=re.sub(r'->\s*(?:m_flags91|Flags91|m_stateFlags|Dead)\b(\s*&\s*1\b)?',lambda m:'->IsDead()' if m[1] or 'Dead' in m[0] else m[0],t)
    t=re.sub(r'\b(HasTC|GetTC|PeekTC|GetInterface)\(((?:&\w+, *)?)(0x[0-9a-fA-F]+|\d+)\b',lambda m:'%s(%s%s'%(m[1],m[2],TCI.get(int(m[3],0),m[3])),t)
    for n,h in (('pair','fable_containers.h'),('list','fable_containers.h'),('CDefPointer','CDefPointer.h'),('CBasicString','fable_string.h')):
        m=re.search(r'(?m)^[ \t]*(namespace std \{ )?template\s*<[^\n]*>\s*(?:struct|class)\s+%s\s*(//[^\n]*\n\s*)?\{'%n,t)
        if m:
            e=span(t,m.end())
            if m[1]: e=t.index('\n',m.end())+1
            t=t[:m.start()]+t[e:]; gone.append(n)
            if n=='CDefPointer' and 'CDefPointer.h' not in t: t=t.replace(inc,'#define FABLE_RETAIL_CDEFPOINTER\n'+inc+'#include "engine/CDefPointer.h"\n',1)
    m=re.search(r'(?m)^[ \t]*template\s*<>\s*class CVectorMap<ETCInterfaceType[^\n{]*\{',t)
    if m: t=t[:m.start()]+'#include "engine/CVectorMap.h"\n'*('engine/CVectorMap.h' not in t)+t[span(t,m.end()):]; gone.append('CVectorMap')
    if 'ETCInterfaceType' in t and 'engine/ETCInterfaceType.h' not in t:
        i=t.index('#define FABLE_RETAIL_'); t=t[:i]+'#include "engine/ETCInterfaceType.h"\n'+t[i:]
    t=re.sub(r'(CIntelligentPointer<([\w ]+)>)\(0\)',r'\1((\2*)0)',t)
    if re.search(r'\bCCharString\b',t) and '#define FABLE_RETAIL_CCHARSTRING\n' not in t[:t.index('#include')+1]:
        i=t.index('#define FABLE_RETAIL_'); t=t[:i]+'#define FABLE_RETAIL_CCHARSTRING\n'+t[i:]
    tn=lambda s:TCI.get(int(s,0),s) if re.match(r'\d',s) else s
    t=re.sub(r'\bGetInterface[VXC]?\(\s*(&\w+)\s*,\s*(\w+)\)',lambda m:'GetTC(%s, %s)'%(tn(m[2]),m[1]),t)
    t=re.sub(r'((?:\w+(?:\(\))?(?:->|\.))*\w+(?:\(\))?)->FindEntry\((\w+)\)->second',lambda m:'&%s->GetTC(%s)'%(m[1],tn(m[2])),t)
    t=re.sub(r'(\w+\*\))((?:\w+(?:\(\))?(?:->|\.))*\w+(?:\(\))?)->GetTC\((TCI_\w+)\)(?=\))',lambda m:'%s&%s->GetTC(%s)'%(m[1],m[2],m[3]),t)
    if 'C3DVector' in gone or ('engine/C3DVector.h' in inc+t and 'C2DVector' not in t): t=re.sub(r'\.([xyz])\b',lambda m:'.'+m[1].upper(),t)
    t=re.sub(r'(\(const CThing\*\)\w+\)|static_cast<const CThing\*>\(\w+\))->GetTC\((TCI_\w+), ',r'\1->PeekTC(\2, ',t)
    if 'engine/C3DVector.h' in inc+t or 'CThing.h' in inc:
        m=re.search(r'(?m)^(?:class|struct) C3DVector\s*\{',t)
        if m: t=t[:m.start()]+t[span(t,m.end()):]; gone.append('C3DVector')
    for l in open(R+'/post.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[0]==a:
            if q[1]=='@D': i=re.search(r'(?m)^(?!//)',t).start(); t=t[:i]+'#define FABLE_RETAIL_%s\n'%q[2]+t[i:]; continue
            o,n=[s.replace('\\n','\n') for s in q[1:3]]
            if o in t: t=t.replace(o,n)
            else: print(a,'POST not found',o[:60])
    open(R+'/hand/%s.cpp'%a,'w').write(t); print(a,'removed',' '.join(gone))
