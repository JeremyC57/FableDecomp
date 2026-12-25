import sys,subprocess; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
import act
K=Kit('C_ACTION_8','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR VT_CCOMBATACTIONBASE','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CCreatureActionBase.h engine/CCombatActionBase.h')
B='CCombatActionBase'
SKIP=set('008adfe0 0090a760 008b9150 008b9190 008c5370 008c5b30 008ce6f0 008ce900 009621f0 0096af60'.split())
FN={}
for b in open(K.A+'fn.txt').read().split('===== ')[1:]:
    a=b[:8]; m=re.search(r'(?m)^(\w+)::\1\(',b)
    if m: FN[a]=(m[1],b[m.start():].rstrip()+'\n')
SW={}; NEWH=[]; exec(open(K.A+'sw.py').read())   # class -> switches of the header that show the whole class
tabs=[l.rstrip('\n').split('\t') for l in open(K.A+'tabs.tsv')]
for tab,c,slots,rr in tabs:
    todo=[a for a in rr.split(',') if a in FN and a not in SKIP and ': '+B+'(' in FN[a][1]]
    if not todo: continue
    U=c.upper(); D1=[]; bod={}
    for a in todo:
        t=FN[a][1]
        for o,n in SUB.get(a,()): assert o in t,(a,o); t=t.replace(o,n)
        assert FN[a][0]==c
        t=re.sub(r'reinterpret_cast<CThing&>\((\w+)\)',r'\1',t); t=re.sub(r'\(CThing&\)(\w+)',r'\1',t); t=t.replace('((CThing*)&owner)->','owner.')
        sig=re.sub(r'\s*\n\s*',' ',re.match(r'\w+::\w+\((.*?)\)\s*:',t,re.S)[1]); a in HAS or D1.append('%s(%s);   // 0x%s'%(c,sig,a.upper())); bod[a]=re.sub(r'\b%s\b'%c,'@',t)
    if c in NEWH:
        for d in ('inc','newinc'): p=K.A+d+'/engine/%s.h'%c; x=open(p).read(); open(p,'w').write(x.replace('%s',''.join('    '+d+'\n' for d in D1),1))
        for a in todo: K.put(a,c,'',bod[a])
        continue
    h=K.have(c)
    if not h: print('NOHDR',c); continue
    k=[m for m in re.finditer(r'^class %s ?: ?public \w+ ?\{.*\n'%c,h,re.M)]; vm=U+'_VIRTUAL_MODEL'
    pos=h.find('#ifdef FABLE_RETAIL_'+vm)
    if pos<0: pos=h.find('defined(FABLE_RETAIL_'+vm)
    s=SW.get(c,vm if pos>=0 else None)
    if s is None: print('NOSWITCH',c); continue
    i=[i for i,m in enumerate(k) if m.start()>pos][0] if pos>=0 and c not in SW else BR.get(c,0)
    if c not in NOED: K.edit(c,D1,i)
    for a in todo: K.put(a,c,s+('' if c in NOED else ' '+U+'_CONSTRUCTORS'),bod[a],inc=INCL.get(a,()))
exec(open(K.A+"hand.py").read())
K.end(); os.system("python3 %stools/pin.py %sinc/engine/*.h | tail -1"%(L,K.A))
