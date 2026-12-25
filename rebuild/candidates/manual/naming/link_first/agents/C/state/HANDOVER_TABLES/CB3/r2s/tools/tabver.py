# tabtry2.py: as tabtry.py, but vtgate2 runs in wt_cb3_t (it needs git), and an own function that differs only in names is NAMES with the pairs in column 7
# ROWFILE SRCDIR OUT.tsv: for every row HEAD's object against SRCDIR/<row>.cpp: own function same?, differing copies (USED marked) of HEAD and of the draft, vtgate2 of the draft
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); T=f'{L}/nv/tt{os.getpid()}'; os.makedirs(T,exist_ok=True); S={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); S.setdefault(c[0],c[1] if len(c)>1 else '')
GW=os.environ['S']+'/wt_cb3_t'
rf,sd,out=sys.argv[1:4]; done={l.split('\t')[0] for l in open(out)} if os.path.exists(out) else set()
def comp(t,r,tag):
    c=f'{T}/{r}.{tag}.cpp'; o=f'{T}/{r}.{tag}.obj'; open(c,'w').write(t.replace('"../src/','"'+os.getcwd()+'/rebuild/src/')); fl=(ent[r].get('CompilerFlags') or '').split()
    e=subprocess.run(['nice','-n','12','python3','-I',LT+'/c32x/fx/cc.py',c,o]+fl,capture_output=True,text=True); os.remove(c)
    return (o,'') if os.path.exists(o) else (None,' '.join(re.findall(r'error C\d+:[^\n]{0,110}',e.stdout+e.stderr)[:2]))
def neq(o,r,me):
    pk=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,r,'--leaf='+me,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines()
    sc,sy=DC.read(o); ref=set()
    for k,i in DC._key(sc).items():
        if k[1].startswith('.debug'): continue
        for of,j,ty in sc[i]['rel']:
            n=sy[j]['name']; n=n.replace('??_E','??_G',1) if n.startswith('??_E') else n
            if n!=k[2]: ref.add(n)
    return {('U:' if x[-1] in ref else '')+x[-1] for x in (l.split('\t') for l in pk if l.startswith('NEQ'))},{x[-1] for x in (l.split('\t') for l in pk) if x[0]=='NOADDR'}
def own(o,me):
    sc,sy=DC.read(o); K=DC._key(sc); i=[K[k] for k in K if k[2]==me]
    if not i: return None
    s=sc[i[0]]; d=next(s[k] for k in ('data','raw','bytes') if k in s); b=bytearray(d)
    return bytes(b),tuple((of,re.sub(r'^\$.*','$',sy[j]['name']).replace('?A0x','?A')[:200] if not sy[j]['name'].startswith('$') else '$',ty) for of,j,ty in s['rel'])
import struct
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; oh=pe+24+struct.unpack_from('<H',X,pe+20)[0]; SE=[struct.unpack_from('<8s4I',X,oh+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
def rd(va):
    for _,vs,v,rs,rp in SE:
        if v<=va-0x400000<v+rs: return struct.unpack_from('<i',X,rp+va-0x400000-v)[0]
PF=os.path.dirname(os.path.abspath(out))+'/PAIRS.tsv'
if not done and os.path.exists(PF): os.remove(PF)
for r in open(rf).read().split():
    if r in done: continue
    h=open(os.environ['HT']+'/rebuild/src/compiled/'+ent[r]['Source'],encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n'); p=f'{sd}/{r}.cpp'
    if not os.path.exists(p): continue
    n=open(p,encoding='utf-8',errors='replace').read(); m=re.findall(r'^// Leaf:\s*(\S+)',h,re.M); me=S.get(r) or (m[0] if m else 'x')
    a,e0=comp(h,r,'h'); b,e=comp(n,r,'n')
    if not b: x=[r,'NOOBJ',e,'','','']
    else:
        mn=(re.findall(r'^// Leaf:\s*(\S+)',n,re.M) or [me])[0]; mn=mn if mn!=me and own(b,mn) else me; x0,x1=own(a,me),own(b,mn); nh,_=neq(a,r,me); nn,na=neq(b,r,mn)
        v=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',b],capture_output=True,text=True,cwd=GW,env={**os.environ,'W':GW,'FABLE_ROOT':GW}).stdout.splitlines(); bad=[l.strip()[:160] for l in v if l.strip().startswith('BAD') or ' BAD ' in l]
        x=[r,'SAME' if x0 and x0==x1 else 'NOLEAF' if not x1 else 'NAMES' if x0 and x0[0]==x1[0] and [(a_,c_) for a_,b_,c_ in x0[1]]==[(a_,c_) for a_,b_,c_ in x1[1]] else 'OWNDIFF',v[-1] if v else '?',' '.join(sorted(nn-nh)),' '.join(sorted(nh)),' | '.join(bad[:4]),' '.join(sorted({p[1]+'>'+q[1] for p,q in zip(x0[1],x1[1]) if p!=q})) if x0 and x1 and len(x0[1])==len(x1[1]) else '']
    if b and x0 and x1 and x0[0]==x1[0] and len(x0[1])==len(x1[1]):       # names that change in the own function: row, old, new, address in Fable.exe (lines for HAND.tsv)
        if mn!=me: open(PF,'a').write('\t'.join([r,me,mn,r])+'\n')
        for (o0,n0,t0),(o1,n1,t1) in zip(x0[1],x1[1]):
            if n0!=n1 and o0==o1:
                ad=int.from_bytes(x0[0][o0:o0+4],'little',signed=True); v=rd(int(r,16)+o0); v=(v+int(r,16)+o0+4-ad if t0==20 else v-ad)&0xffffffff
                open(PF,'a').write('\t'.join([r,n0,n1,'%08x'%v])+'\n')
    open(out,'a').write('\t'.join(x)+'\n')
    KO=os.environ['R2S']+'/obj' if out.endswith('/out/try.tsv') else ''
    for o,q in ((a,'h'),(b,'n')):
        if o and KO: os.makedirs(f'{KO}/{q}',exist_ok=True); os.replace(o,f'{KO}/{q}/{r}.obj')      # for strong.py (step 6b)
        elif o: os.remove(o)
