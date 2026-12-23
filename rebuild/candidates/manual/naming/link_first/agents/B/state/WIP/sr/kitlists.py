#!/usr/bin/env python3
# Use: python3 kitlists.py TREE HAND.tsv KIT.tsv   (before a build; a few seconds)
# TREE = your own FullDecomp clone (read only). HAND.tsv = owner, old, new, target; KIT.tsv = address, family, kind, side, route, target_spelling, owner_rows, flags.
# FORMAT and EH lines are stops (exit 1); each one ends a build of the respell builder after some 15 minutes:
#   FORMAT  a wrong column count, an address that is not 8 hex digits, a space or an empty entry in owner_rows (rows are parted by a comma alone), an owner that is no landed row
#   EH      a row whose own name changes and whose object holds __ehhandler$<old name>: HAND and KIT need the line for the handler (target = its thunk)
# LOOK lines (exit 2 when there is no stop):
#   LOOK PAIR  a renaming HAND line without its KIT line (target, new name, owner) or a KIT owner without a HAND line. B_VECCLEAR_3, B_DSHOW_2 and B_SH_LISTBASE_2
#           have such lines and built: a change may stand in one of the two files alone.
#   LOOK    the same line for each unwinding row of the kit (address from 0x01210000, an owner in HAND.tsv) whose file includes the file of that row, directly or in steps.
#           Needed when the row is proven by the whole object (B_STRONG_31B stopped without it); not needed when it is proven by leafeq --eh, because its object
#           changes in more than names (B_REVERB_3A passed without it).
# NOTE lines are no stop: such unwinding rows outside the kit. The builder asks for them only when a changed header reaches them too; the README says that they are not staged.
# The symbols come from the shared orphan_cache; for a row without an entry there the retail prologue decides (push -1, push handler).
import sys,os,re,struct,subprocess
T,HF,KF=sys.argv[1:4]; T=os.path.abspath(T); C=os.environ.get('ORPHAN_CACHE','/opt/fable_lane/orphan_cache'); EXE=os.environ.get('FABLE_EXE','/opt/fable_retail/Fable.exe'); bad=look=0; HX=re.compile('[0-9a-f]{8}$')
def say(k,*x):
    global bad,look; print(k,*x); bad+=k not in('NOTE','LOOK'); look+=k=='LOOK'
def rows(f,n,head):
    out=[]
    for i,l in enumerate(open(f,encoding='utf-8',errors='replace').read().split('\n')):
        if not l.strip() or l.startswith('#') or (i==0 and l.startswith(head)): continue
        q=l.split('\t')
        if len(q)<n: say('FORMAT',os.path.basename(f),'line',i+1,'has',len(q),'columns, not',n); continue
        out.append((i+1,q))
    return out
SRC={}
for p in subprocess.run(['git','-C',T,'ls-tree','-r','--name-only','HEAD','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if m: SRC[m[1]]=p
H=rows(HF,4,'owner\t'); K=rows(KF,7,'address\t'); HL=set(); HO=set(); KL=set()
for i,q in H:
    for x in (q[0],q[3]):
        if not HX.match(x): say('FORMAT','HAND line',i,'address',repr(x))
    if q[0] not in SRC: say('FORMAT','HAND line',i,'owner',q[0],'is no landed row')
    HL.add(tuple(q[:4])); HO.add((q[0],q[3],q[2]))
for i,q in K:
    if not HX.match(q[0]): say('FORMAT','KIT line',i,'address',repr(q[0]))
    for o in q[6].split(','):
        if not HX.match(o): say('FORMAT','KIT line',i,'owner_rows',repr(q[6])); break
        if o not in SRC: say('FORMAT','KIT line',i,'owner',o,'is no landed row')
        KL.add((o,q[0],q[5]))
        if (o,q[0],q[5]) not in HO: say('LOOK','PAIR','KIT line',i,o,q[0],q[5][:120],'has no HAND line')
for o,old,new,t in sorted(HL):
    if old!=new and (o,t,new) not in KL: say('LOOK','PAIR','HAND',o,t,new[:120],'has no KIT line')
# includes of row files in row files
INC={}
r=subprocess.run(['git','-C',T,'grep','-hE','--heading','--break',r'^#include "[^"]*src/compiled/[^"]*_[0-9a-f]{8}\.cpp"','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout
cur=None
for l in r.split('\n'):
    m=re.match(r'HEAD:.*_([0-9a-f]{8})\.cpp$',l)
    if m: cur=m[1]; continue
    m=re.match(r'#include "[^"]*_([0-9a-f]{8})\.cpp"',l)
    if m and cur: INC.setdefault(m[1],set()).add(cur)
OWN={q[0] for q in HL}
def users(a):
    seen=set(); w=[a]
    while w:
        for u in INC.get(w.pop(),()):
            if u not in seen: seen.add(u); w.append(u)
    return seen
P={o:(old,new) for o,old,new,t in HL if o==t and old!=new and '__ehhandler$' not in old}
want={o for o in P}|{u for o in P for u in users(o) if u>='01210000'}; SYM={}
for e in os.scandir(C):
    if e.name[:8] in want and e.name.endswith('.tsv'):
        SYM.setdefault(e.name[:8],set()).update(l.split('\t')[1].rstrip('\n') for l in open(e.path,encoding='utf-8',errors='replace') if '__ehhandler$' in l)
d=open(EXE,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',d,so+8)
def thunk(a):
    b=d[rp+int(a,16)-0x400000-va:][:48]; i=b.find(b'\x6a\xff\x68'); return '%08x'%struct.unpack_from('<I',b,i+3) if 0<=i<=40 else '????????'
n=0
for o,(old,new) in sorted(P.items()):
    a,b='__ehhandler$'+old,'__ehhandler$'+new
    t=thunk(o)
    if a not in SYM[o] if o in SYM else t=='????????': continue
    n+=1
    for u in [o]+sorted(x for x in users(o) if x>='01210000'):
        if u in SYM and a not in SYM[u]: continue
        k='EH' if u==o else 'LOOK' if u in OWN else 'NOTE'; g=[q for q in HL if q[:3]==(u,a,b)]
        if not g: say(k,'HAND needs:' if k!='NOTE' else 'outside the kit, holds the old name:',u,a,b,t)
        elif t!='????????' and g[0][3]!=t: say(k,'HAND target of',u,'is',g[0][3],'not',t)
        elif (u,g[0][3],b) not in KL: say(k,'KIT needs:',t,b,'owner',u)
print('kitlists: %d HAND lines, %d KIT lines, %d renamed rows, %d with an EH handler: %s'%(len(H),len(K),len(P),n,'%d stops, %d to look at'%(bad,look) if bad or look else 'clean')); sys.exit(1 if bad else 2 if look else 0)
