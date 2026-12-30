# pk5.py KIT [write]: gate step 5 on the objects of a built kit, before the gate: pk_all on the new object of every row; NEQ lines HEAD's object lacks, and no-home copies the leaf reaches that are new or
# changed in bytes. For a reached ??_G copy the retail address is slot 0 of the class table in step6's reading; `write` puts the addr: lines in the kit's NOHOME_BOOK.tsv.
import sys,os,subprocess,re,collections,glob; from concurrent.futures import ThreadPoolExecutor
L=os.environ['L'];K=sys.argv[1];O=f'{L}/b/{K}';os.chdir(os.environ['W']);sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from objeq_rename import N
PK=os.environ['LT']+'/pk_all/pk_all.py'; NH='rebuild/oracles/nohome_copies.tsv'; own=[l.split('\t')[:2] for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]]
extra=f'{L}/in/{K}/nh.tsv'; t=open(NH).read(); 
if os.path.exists(f'{O}/NOHOME_BOOK.tsv'): t+=''.join(x+'\n' for x in open(f'{O}/NOHOME_BOOK.tsv').read().splitlines()[1:])
open(extra,'w').write(t)
def pk(a,leaf,w): 
    r=subprocess.run(['python3','-I','-B',PK,f'{O}/_work/obj/{a}.{w}.obj',a,'--leaf='+leaf,'--tsv','--nohome='+extra,'--reach-vtables','--class-tables'],capture_output=True,text=True)
    if 'Traceback' in r.stderr or not r.stdout.strip(): sys.exit(f'PK_ALL FAILED {a} {w}: '+r.stderr[-300:])   # an empty answer is no answer
    r=r.stdout
    return [l.split('\t') for l in r.splitlines() if not l.startswith('#')]
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        x=s[i]
        if k[1].startswith('.text') and isinstance(k[2],str): d[k[2]]=(x['size'],x['raw'],[(o,t,N(y[j]['name']) if not y[j]['name'].startswith('$') else '$') for o,j,t in x['rel']])
    return d
def f(x):
    a,leaf=x; R=pk(a,leaf,'new'); out=[]; H=Q=None
    neq=[r for r in R if r[0] in('NEQ','NEQ_AMBIG')]
    if neq:
        h={r[-1] for r in pk(a,leaf,'head') if r[0] in('NEQ','NEQ_AMBIG')}
        out+=[(a,'NEQ-GAINED',r[2],r[-1]) for r in neq if r[-1] not in h]
        old=sorted({r[-1] for r in neq if r[-1] in h})   # a copy that differed at HEAD already: the gate's own judge says whether the kit changes it (then it counts as gained too)
        if old:
            od=f'{O}/_work/debtcmp'; os.makedirs(od,exist_ok=True)
            j=subprocess.run(['python3',os.environ['LT']+'/coordinator/kit/debt_changed.py',f"{os.environ['KITS']}/{K}",a,f'{O}/_work/obj/{a}.new.obj',f'{O}/_work/obj/{a}.head.obj',od],input='\n'.join(old)+'\n',capture_output=True,text=True)
            if j.returncode: out.append((a,'JUDGE FAILED '+j.stderr[-200:],'-','-'))
            for x in set(j.stdout.split('\n')): out+=[(a,'NEQ-CHANGED',r[2],r[-1]) for r in neq if x and r[-1]==x]
    for r in R:
        if r[0] in('NOADDR','NOHOME_NEQ') or r[0].startswith('NOHOME_B'):
            if r[4]!='pickany' or 'y' not in(r[7],r[8]): continue
            if H is None: H,Q=sect(f'{O}/_work/obj/{a}.head.obj'),sect(f'{O}/_work/obj/{a}.new.obj')
            s=N(r[-1])
            if s in H and H[s]==Q.get(s) and r[0]!='NOHOME_NEQ': continue   # as the gate: size, bytes AND relocation symbols
            if s in H and r[0]!='NOHOME_NEQ':   # changed: the gate's own judge (kit/debt_changed.py, HEAD's copy under the kit's respells)
                od=f'{O}/_work/debtcmp'; os.makedirs(od,exist_ok=True)
                j=subprocess.run(['python3',os.environ['LT']+'/coordinator/kit/debt_changed.py',f"{os.environ['KITS']}/{K}",a,f'{O}/_work/obj/{a}.new.obj',f'{O}/_work/obj/{a}.head.obj',od],input=r[-1]+'\n',capture_output=True,text=True)
                if j.returncode: out.append((a,'JUDGE FAILED '+j.stderr[-200:],r[5],r[-1])); continue
                if not j.stdout.strip(): continue
            out.append((a,r[0]+' reached '+('changed' if s in H else 'new'),r[5],r[-1]))
        elif r[0]=='NOHOME_EQ' and os.path.exists(f'{O}/NOHOME_BOOK.tsv') and r[-1] in open(f'{O}/NOHOME_BOOK.tsv').read(): out.append((a,'booked EQ',r[2],r[-1]))
    return out
A=[y for z in ThreadPoolExecutor(1).map(f,own) for y in z]
slot0={}
for p in glob.glob(f'{O}/_work/vt/n_*.txt'):
    for l in open(p):
        m=re.match(r'\s+0 OK ([0-9a-f]{8}) (\?\?_E\S+) \?\?_G by name',l)
        if m: slot0.setdefault('??_G'+m.group(2)[4:],set()).add(m.group(1))
B=collections.OrderedDict()
for a,k,n,s in A:
    print(a,k,n,s[:200],'slot0',','.join(slot0.get(s,[])) or '-')
    if k.startswith('NOADDR') and len(slot0.get(s,()))==1: B.setdefault(s,(list(slot0[s])[0],[]))[1].append(a)
print(K,len(own),'rows,',len(A),'findings,',len(B),'with a slot-0 home')
if 'write' in sys.argv and B:
    for d in (O,f"{os.environ['KITS']}/{K}"):
        p=d+'/NOHOME_BOOK.tsv'; t=open(p).read() if os.path.exists(p) else 'symbol\tshape\tsource\tnote\n'
        for s,(h,rs) in B.items(): t+=f"{s}\taddr:{h}\t{K}\tslot 0 of the class table these rows store (reached by the leaf through the ??_E alias): {' '.join('0x'+x.upper() for x in rs)}; gate step 5 grades the copy at 0x{h.upper()}\n"
        open(p,'w').write(t)
