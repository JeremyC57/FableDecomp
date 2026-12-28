# copychk.sh KIT [OBJDIR] : (main, 2026-12-25) before every build: every copy with a home in the kit's new objects against Fable.exe (the reader of stagecheck.sh, uc_count.py --all, call targets included);
# differing ones that the row's HEAD object does not have must be 0. A thin row of a kit row is read through its parent's trial object. OBJDIR (ROW.new.obj, ROW.head.obj of a build) is used for rows whose text is not newer.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; cd $S/wt_cb2_g; export W=$S/wt_cb2_g FABLE_ROOT=$S/wt_cb2_g FABLE_EXE; K=$1; R=$L/r/$K; D=$R/cc; rm -rf "${R:?}/cc"; mkdir -p $D/new $D/head
python3 - $K "$2" > $D/pick.txt <<'P'
import sys,re,os,shutil,collections,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/%s/'%sys.argv[1]; B=sys.argv[2]; rows=open(R+'in.txt').read().split(); T={a:open(R+'e/%s.cpp'%a,encoding='latin-1').read() for a in rows}
def par(a):
    c=[l for l in T[a].splitlines() if l.strip() and not l.strip().startswith('//')]; m=re.match(r'\s*#\s*include\s*"\.\./src/compiled/\S*?([0-9a-f]{8})\.cpp"',c[0]) if len(c)==1 else None
    return m[1] if m else None
newinc=max([os.path.getmtime(f) for f in glob.glob(R+'inc/*/*.h')] or [0]); n=0; hn=0
for a in rows:
    q=a; s=set()
    while par(q) in T and q not in s: s.add(q); q=par(q)
    c=R+'e/%s.cpp'%q; o=R+'e/%s.obj'%q; b=B+'/%s.new.obj'%q if B else ''
    pick=max([p for p in (o,b,R+'cmp/%s.new.obj'%q) if p and os.path.exists(p)] or [''],key=lambda p:os.path.getmtime(p) if p else 0)
    if not pick or os.path.getmtime(pick)<os.path.getmtime(c): print('STALE' if pick else 'NO OBJECT',a,'object of',q); n+=1; continue
    if os.path.getmtime(pick)<newinc: hn+=1
    shutil.copy(pick,R+'cc/new/%s.obj'%a)
    if q!=a: print('THROUGH',a,q)
    for h in (B+'/%s.head.obj'%a if B else '',R+'cmp/%s.head.obj'%a):
        if h and os.path.exists(h): shutil.copy(h,R+'cc/head/%s.obj'%a); break
    else: print('NO HEAD',a)
D=collections.OrderedDict()
N={}
for a in rows:
    m=re.search(r'^// Leaf:\s*(\?\S+)',T[a],re.M)
    if m: N[a]=m[1]
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
N.update({_a:_n for _a,(_o,_n) in hand0.own(R).items()})
open(R+'cc/kit.tsv','w').write(''.join('%s\t%s\n'%x for x in N.items()))
with open(R+'cc/homes.tsv','w') as f:
    for a,z in N.items(): f.write('%s\t%s\n'%(a,z))
    for l in open(S+'research/gs/leafhomes.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[0] not in N: f.write(l)
print('rows',len(rows),'stale',n,'objects older than the newest header',hn)
P
export L=$S/research/gs LEAFHOMES=$D/homes.tsv PYTHONPATH=$S/research/gs:$S/lanes/CB1/t
KITHOMES=$D/kit.tsv nice -n 12 python3 $S/lanes/CB2/r/ucc.py --all $D/new $R/in.txt > $D/new.out 2>$D/new.err; nice -n 12 python3 $S/lanes/CB2/r/ucc.py --all $D/head $R/in.txt > $D/head.out 2>$D/head.err
python3 - $D $K <<'P'
import sys,re
D,K=sys.argv[1:]; key=lambda l:(l.split('\t')[0],l.split('\t')[-1]); rd=lambda f:[l for l in open(D+'/'+f).read().split('\n') if l.count('\t')>=5 and 'DIFF' in l]
import struct,os,functools
@functools.lru_cache(None)
def obj(p):   # symbol -> (bytes, relocations by name) of every defined function
    b=open(p,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; i=0; N={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); q=q.decode('latin-1'); q='$L+%x'%struct.unpack_from('<I',b,o+8)[0] if q.startswith('$L') and q[2:].isdigit() else q; q=re.sub('A0x[0-9a-f]{8}','A0x',q); N[i]=(q,struct.unpack_from('<h',b,o+12)[0]); i+=1+b[o+17]
    F={}
    for q,s in N.values():
        if q.startswith('?') and s>0:
            h=20+40*(s-1); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
            F[q]=(b[ptr:ptr+sz],tuple((struct.unpack_from('<I',b,rp+10*j)[0],N[struct.unpack_from('<I',b,rp+10*j+4)[0]][0]) for j in range(nr)))
    return F
def moved(l):   # a compiler label $L<number> is read as its place in the section: its number counts through the file and changes with a line elsewhere (00f2d6e0, 2026-12-27)
    # step 5 "NEQ changed": the copy differed at HEAD already, but its bytes are not HEAD's bytes any more (C_PGUIDEF_1 0064ae80 HasTC, 2026-12-27)
    r=l.split('\t')[0].split()[-1]; s=l.split('\t')[-1]; x,y=(D+'/%s/%s.obj'%(w,r) for w in ('head','new')); s=re.sub('A0x[0-9a-f]{8}','A0x',s)   # 2026-12-28: a name with the hash of an unnamed namespace was never found in the HEAD object, so a change of such a copy went unseen (00809a70 in C_COPYHOME_1)
    return os.path.exists(x) and os.path.exists(y) and s in obj(x) and s in obj(y) and obj(x)[s]!=obj(y)[s]
old={key(l) for l in rd('head.out')}; new=[l for l in rd('new.out') if key(l) not in old or moved(l)]; t=open(D+'/new.out').read()
for l in open(D+'/pick.txt'):
    if l.startswith(('STALE','HEADER','NO HEAD','rows')): print(K,l.strip())
if 'Traceback' in open(D+'/new.err').read()+open(D+'/head.err').read() or 'READ ALL' not in t or 'READ ALL' not in open(D+'/head.out').read(): print(K,'READER FAILED')
import re,os
nr=len(open(D+'/../in.txt').read().split()); rr=re.findall(r'READ ALL (\d+)',t)
if not rr or int(rr[-1])!=nr: print(K,'READER FAILED: read',rr,'of',nr,'rows')   # 2026-12-27: in.txt on one line was read as one row, and the check passed with 0 copies
rf='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/extra/%s/DIFFCOPY_REF.tsv'%K   # 2026-12-26: copies that A let in as open work (C_STREAMTAB_1); the gate proves each of them again (harmless_copy.py)
import os
nm={(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(rf)) if len(q)>3} if os.path.exists(rf) else set()
opn=[l for l in new if any(a in l.split('\t')[0]+' '+l.split('\t')[1] and s==l.split('\t')[-1] for a,s in nm)]; new=[l for l in new if l not in opn]
for l in opn: print('OPEN COPY',l)   # 2026-12-28: whole line, a long symbol was cut and pkdok.py read half of it
for l in new: print('NEWDIFF',l)
H='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/HAND0.tsv'%K; import os
kn={q[2] for q in (l.rstrip('\n').split('\t') for l in open(H)) if len(q)>2 and q[1]!=q[2]} if os.path.exists(H) else set()   # CB1's kitname.sh: a differing copy under a name that the kit gives, at HEAD too
hit=[l for l in rd('new.out') if l.split('\t')[-1] in kn]
for l in hit: print('KITNAME',l[:260])
print(K,'kit names',len(kn),'hits',len(hit))
print(K,'copies equal',t.count('\nEQUAL ')+t.startswith('EQUAL '),'differing as at HEAD',len(rd('new.out'))-len(new),'COPIES DIFFERENT, NEW',len(new))
P
