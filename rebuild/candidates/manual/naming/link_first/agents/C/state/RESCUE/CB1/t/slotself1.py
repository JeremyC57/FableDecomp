"""slotself1.py KIT OBJDIR [BASEKIT...]: CB2's slotself.py (read from its place, not copied) on a kit of this lane. OBJDIR holds ROW.new.obj.
It only lays out the inputs the tool wants (new_names.tsv: own names of the kit and of BASEKITs that land before it; in.txt; cmp/) under $L/ss and gives it, for a
class table that HEAD binds nowhere, the address that the kit's HAND.tsv binds."""
import os,sys,re,glob,collections
S=os.environ['S']+'/'; L=os.environ['L']+'/'; KITS=os.environ['KITS']+'/'; K,O=sys.argv[1:3]; B=sys.argv[3:]
D=L+'ss/r/%s/'%K; os.makedirs(D+'cmp',exist_ok=True)
for f in glob.glob(D+'cmp/*'): os.unlink(f)
names={}; TB=collections.defaultdict(set)
def hand(k):
    for p in (KITS+k+'/logs/HAND.tsv',L+'k/%s/HAND.tsv'%k):
        if os.path.exists(p): return p
for k in B+[K]:
    s=KITS+k+'/SELF_SYMBOLS.tsv'
    if os.path.exists(s):
        for l in open(s):
            q=l.rstrip('\n').split('\t')
            if len(q)>1 and re.match(r'[0-9a-f]{8}$',q[0]): names[q[0]]=q[1]
    h=hand(k)
    for l in open(h):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and re.match(r'[0-9a-f]{8}$',q[3]):
            if q[2].startswith('??_7'): TB[q[2]].add(q[3])
            if q[0]==q[3] and not os.path.exists(s): names[q[0]]=q[2]
for k in B+[K]:
    for p in (KITS+k+'/VT_ACCEPT.tsv',L+'k/%s/VT_ACCEPT.tsv'%k):
        if os.path.exists(p):
            for m in re.finditer(r'(\?\?_7\S+?@@6B@) 0x([0-9A-Fa-f]{8})',open(p).read()): TB[m[1]].add(m[2].lower())
for l in open(L+'v12/pk/alltabs.lst'):      # table<TAB or blank>class of the libpk lists, read from the constructors
    q=l.split()
    for x in q:
        if x.startswith('??_7') and re.match(r'(0x)?[0-9a-fA-F]{8}$',q[0]) and x not in TB: TB[x].add(q[0].lower()[-8:])
for p in glob.glob(L+'v12/*/tabs.tsv'):          # tabaddr.py: table symbol and the address that the own function stores in Fable.exe
    for l in open(p):
        q=re.split(r'\s+',l.strip()); s=[x for x in q if x.startswith('??_7')]; a=[x[-8:].lower() for x in q if re.match(r'(0x)?0[0-9a-fA-F]{7}$',x)]
        if len(s)==1 and a and s[0] not in TB: TB[s[0]].add(a[0])
MOVED={}                                         # a table name whose HEAD line the kit deletes and that it binds to another address (TABLE_CHANGES.tsv): read at the new address
for k in B+[K]:
    p=KITS+k+'/TABLE_CHANGES.tsv'
    if os.path.exists(p):
        r=[l.rstrip('\n').split('\t') for l in open(p)]; de={(q[1],q[2]) for q in r if q[0]=='delete'}
        for q in r:
            if q[0]=='add' and q[1].startswith('??_7') and any(s==q[1] and x!=q[2] for s,x in de): MOVED[q[1]]=q[2]; print('MOVED',q[1],q[2])
open(D+'new_names.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(names.items())))
rows=[r[:8] for r in open(KITS+K+'/rows.txt').read().split('\n') if r] if os.path.exists(KITS+K+'/rows.txt') else [l.split('\t')[0] for l in open(L+'v12/%s.lst'%K) if l.strip()]
if glob.glob(O+'/*.n.obj'): rows=sorted(os.path.basename(f)[:8] for f in glob.glob(O+'/*.n.obj'))   # trial objects of ktrial.py
open(D+'in.txt','w').write('\n'.join(rows)); n=0
for r in rows:
    f=O+'/%s.new.obj'%r
    if not os.path.exists(f): f=O+'/%s.n.obj'%r
    if not os.path.exists(f): f=O+'/%s.obj'%r
    if os.path.exists(f): os.symlink(f,D+'cmp/%s.new.obj'%r); n+=1
print('rows',len(rows),'objects',n)
t=open(S+'lanes/CB2/tools/slotself.py').read()
a="L=S+'lanes/CB2/'"; assert t.count(a)==1; t=t.replace(a,'L=%r'%(L+'ss/'))
a='SELF={}\n'; assert t.count(a)==1
t=t.replace(a,'_bt=g["bound_table"]\ndef _b(vs,mg):\n    if vs in MV_: return (int(MV_[vs],16),[],[])\n    r=_bt(vs,mg); x=TB_.get(vs,())\n    return r if r[0] or len(x)!=1 else (int(min(x),16),[],[])\ng["bound_table"]=_b\n'+a,1)
sys.argv=['slotself.py',K]; exec(compile(t,'slotself','exec'),{'__name__':'__main__','TB_':TB,'MV_':MOVED})
