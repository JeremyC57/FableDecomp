# ptrsw.py KIT : rows named by gcopy.py whose copy of ??_G of CIntelligentPointer<T> differs get the landed size switch (before the first #include); thin rows: the parent
import sys,re,subprocess,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; K=sys.argv[1]
SW={'CThingCreatureBase':'TARGET_CREATURE_POINTER_OWNER_PASS32','CThingObject':'TAVERN_TABLE_POINTER_OWNER_PASS33','CThingAICreature':'TRESPASSER_CREATURE_POINTER_OWNER_PASS32','CThingDeadCreature':'CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY'}
o=subprocess.run(['python3',R+'gcopy.py',K],capture_output=True,text=True).stdout; ed=[]
for m in re.finditer(r'(?m)^\s+(\w{8}) \?\$CIntelligentPointer@V(\w+)@@ ',o):
    a=m[1]
    while 1:
        p=R+K+'/e/%s.cpp'%a; t=open(p,encoding='latin-1',newline='').read(); q=re.search(r'#include "\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',t)
        if not q: break
        a=q[1]
        if not os.path.exists(R+K+'/e/%s.cpp'%a): print('PARENT OUTSIDE',m[1],a); break
    if q: continue
    s='#define FABLE_RETAIL_'+SW[m[2]]
    if s in t: print('HAS IT',a,m[2]); continue
    i=t.index('#include'); nl='\r\n' if '\r\n' in t else '\n'
    b=t.rfind('#define',0,i); j=t.index('\n',b)+1 if b>=0 else i
    # a define that stands after an #ifndef line keeps its place
    t=t[:j]+s+nl+t[j:]; open(p,'w',encoding='latin-1',newline='').write(t); ed.append(a)
print(K,'edited',sorted(set(ed)))
