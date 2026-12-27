# selchange.py KIT : homes whose COMDAT selection changes, HEAD's object (r/KIT/cmp/A.head.obj) against the trial object (e/A.obj, or its thin parent's) -> lines and the README sentence
import sys,struct,os,subprocess,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/%s/'%K
sys.path.insert(0,S+'wt_cb2_g/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit')
from home_change import kind as KIND   # main, 2026-12-27 (C_PSCTAB_1, ??$__copy): the gate's own rule, not a copy of it
def sels(p):
    b=open(p,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; so,ns,oh=struct.unpack_from('<IIH',b,8); st=so+18*ns; D={}; sec={}; i=0; syms=[]
    while i<ns:
        o=so+18*i; q=b[o:o+8]; nm=q.rstrip(b'\0') if q[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0]
        v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8); syms.append((nm.decode('latin-1'),v,s,c))
        if c==3 and a and v==0 and s>0 and s not in sec: sec[s]=b[o+18+14]
        i+=1+a
    for nm,v,s,c in syms:
        if s>0 and c==2: D[nm]=sec.get(s,0)
    return D
head={}
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[1]: head[q[0]]=q[1]
new=dict(l.rstrip('\n').split('\t')[:2] for l in open(R+'new_names.tsv') if '\t' in l) if os.path.exists(R+'new_names.tsv') else {}
def leaf(f):
    try: m=re.search(r'Leaf:\s*(\S+)',open(f,encoding='latin-1').read()); return m[1] if m else None
    except OSError: return None
W={0:'plain',1:'strong',2:'pick-any'}; ch=[]; same=[]; nm=0; miss=[]
for a in open(R+'in.txt').read().split():
    p=subprocess.run(['python3',L+'r/thinp.py',K,a],capture_output=True,text=True).stdout.strip()
    n=R+'e/%s.obj'%(p or a); h=R+'cmp/%s.head.obj'%a
    B=L+'w_%s/%s/_work/obj/%s'%(K,K,a)   # a row without a trial object (a thin row of a landed file): the build's objects
    if not os.path.exists(n): n=R+'e/%s.obj'%a   # the parent is a landed file outside the kit: the row's own trial object (2026-12-27)
    if not os.path.exists(n): n=B+'.new.obj'
    if not os.path.exists(h): h=B+'.head.obj'
    if not(os.path.exists(n) and os.path.exists(h)): miss.append(a+':noobj'); continue
    if a not in head: head[a]=leaf((glob.glob(S+'wt_cb2_g/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))+['-'])[0]) or leaf(R+'e/%s.cpp'%a) or '-'
    H,N=sels(h),sels(n); s0,s1=head[a],new.get(a,head[a])
    if s1 not in N and s0 in N: s1=s0
    if s1 not in N: s1=leaf(R+'e/%s.cpp'%a) or s1
    if s0 not in H and s1 in H: s0=s1
    if s0 not in H or s1 not in N: miss.append(a+(':head' if s0 not in H else ':new')); continue
    nm+=1
    same.append('%s %s'%(a,W.get(N[s1],N[s1]))) if H[s0]==N[s1] else None
    if H[s0]!=N[s1]: ch.append((a,W.get(H[s0],H[s0]),W.get(N[s1],N[s1]),KIND(s1) or 'OTHER',s1))
for c in ch: print(*c)
_f=[x for x in (S+'lanes/CB2/extra/'+K+'/HOME_CHANGE.tsv',) if os.path.exists(x)]; _hc={l[:8] for x in _f for l in open(x) if l[:2]=='00'}   # 2026-12-26: the README cites the file, so it has to hold the lines
_need={c[0] for c in ch if c[3]=='OTHER' and c[1]=='strong'}
_nm={m[:8] for m in miss}; _x=sorted(_hc-{c[0] for c in ch}-_nm)
print('HOMECHANGE',K,'without a line',sorted(_need-_hc),'line without a change',_x,'line of a row not measured yet',sorted(_hc&_nm),'-> OK' if not _need-_hc and not _x else '-> STOP')
_t=S+'lanes/CB2/extra/'+K+'/TO_STRONG.tsv'; _ts={l[:8] for l in open(_t) if l[:2]=='00'} if os.path.exists(_t) else set(); _st={c[0] for c in ch if c[2]=='strong'}; print('TOSTRONG',K,'without a line',sorted(_st-_ts),'line without a change',sorted(_ts-_st),'-> OK' if _st==_ts else '-> STOP')
print('SAME',*same,sep=';')
print('measured',nm,'changed',len(ch),'not measured',miss)
g={}
for c in ch: g.setdefault((c[1],c[2]),[]).append(c)
def part(v):
    o=[]
    for k,w in (('deleting destructor','deleting destructors'),('template','template functions and members of class templates')):
        c=sum(x[3]==k for x in v)
        if c: o.append('%d %s'%(c,w if c>1 else {'deleting destructor':k,'template':'template function or member of a class template'}[k]))
        if c and k=='template': o[-1]+=' ('+', '.join('0x'+x[0].upper() for x in v if x[3]==k)+')'
    x=['0x'+c[0].upper() for c in v if c[3]=='OTHER']
    if x and v[0][2]=='strong': o.append('%s with the reason in TO_STRONG.tsv (%s)'%(len(x),', '.join(x)))
    elif x: o.append('%s with the reason in HOME_CHANGE.tsv (%s)'%(len(x),', '.join(x)))
    return ', '.join(o)
s='- **Selection change (step 7d).** '+(' '.join('%d homes, %s, go from %s to %s: %s.'%(len(v),', '.join('0x'+c[0].upper() for c in v),k[0],k[1],part(v)) for k,v in g.items()) if ch else 'No home changes.')
open(R+'selchange.txt','w').write(s+'\n'); print(s)
