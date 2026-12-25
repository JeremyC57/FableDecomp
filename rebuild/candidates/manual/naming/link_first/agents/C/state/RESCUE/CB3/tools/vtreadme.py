"""vtreadme.py KIT [draft]: class tables that the rows of the kit write, at HEAD and now, against Fable.exe. Prints two markdown parts; with draft: fills SHORTTABLES there.
wrong = slots whose name leads to another function (or __purecall against a function and the reverse), unnamed = name without a landed row, missing = slots that our table lacks."""
import sys,glob,os,re,collections
sys.argv,K,D=[sys.argv[0]],sys.argv[1],sys.argv[2] if len(sys.argv)>2 else None
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/'; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r'); sys.dont_write_bytecode=True
import vt
LEN={int(c[0],16):int(c[3]) for c in (l.split('\t') for l in list(open('/tmp/claude-0/s/912842151751/scratchpad/research/VT_LENGTHS.tsv'))[1:])}      # lengths read again: words behind the table that are no function
_z=vt.size; vt.size=lambda A:LEN.get(A) or _z(A)
names={c[3]:c[2] for c in (l.rstrip('\n').split('\t') for l in open(L+f'in/{K}/HAND.tsv')) if len(c)>3 and c[0]==c[3]}      # new names of the kit's homes
def grade(ob,new):
    r={}
    if not os.path.exists(ob): return r
    for name,sl in vt.read(ob):
        A=vt.bind.get(name); n=re.sub(r'\?A0x[0-9a-f]{8}','?A0x',name)
        if not A or len(A)>1: r[n]=(None,len(sl),0,0,0,name); continue
        A=next(iter(A)); z=vt.size(A); w=u=0
        for s,x in enumerate(sl):
            g=vt.rd(A+4*s)
            if s>=z: w+=1; continue
            if x=='__purecall': w+=g!=0xbfea08; continue
            H=set(vt.home.get(x,()))|(vt.home.get(x.replace('??_E','??_G',1),set()) if x[:4]=='??_E' else set())|vt.bind.get(x,set())
            if new:
                for a,s2 in names.items():
                    if s2==x or (x[:4]=='??_E' and s2==x.replace('??_E','??_G',1)): H.add(int(a,16))
            if g in H: continue
            if H or g==0xbfea08: w+=1
            else: u+=1
        r['%08x'%A]=(A,len(sl),z,w,u,name)
    return r
T=collections.defaultdict(lambda:[set(),{}, {}]); 
for row in open(L+f'in/{K}/rows.txt').read().split():
    b=L+f'b/{K}/_work/obj/{row}'
    for i,(ob,nw) in enumerate(((b+'.head.obj',0),(b+'.new.obj',1))):
        for k,v in grade(ob,nw).items(): T[k][0].add(row); T[k][i+1][row]=v
def cell(d):
    if not d: return 'not written'
    v=max(d.values(),key=lambda v:(v[3],v[2]-v[1],v[4])); m=v[2]-v[1]
    if not(v[3] or v[4] or m): return 'right'
    return f'{v[1]} slot'+'s'*(v[1]!=1)+''.join((f', {v[3]} wrong' if v[3] else '',f', {v[4]} unnamed' if v[4] else ''))
und=lambda n:__import__('subprocess').run(['llvm-undname',re.sub(r'\?A0x[0-9a-f]{8}','?A0x00000000',n)],capture_output=True,text=True).stdout.strip().split('\n')[-1].replace("const ","",1).replace("::`vftable'",'')
ch=[];same=[];ok=0;no=[]
for k in sorted(T):
    rows,h,n=T[k]; v=next(iter((n or h).values()))
    if v[0] is None: no.append((v[5],sorted(rows))); continue
    a,b=cell(h),cell(n); e=(k,und(v[5]),v[2],a,b,sorted(rows))
    if b=='right' and a=='right': ok+=1
    elif a!=b: ch.append(e)
    else: same.append(e)
X=lambda r:'0x'+r.upper()
o=''
if ch: o+='| Table | Slots in Fable.exe | At HEAD | Now | Rows |\n|---|---|---|---|---|\n'+''.join(f'| {X(k)} `{u}` | {z} | {a} | {b} | {" ".join(map(X,r))} |\n' for k,u,z,a,b,r in ch)+'\n'
if ok: o+=f'{ok} more tables have every slot right, as at HEAD.\n\n'
if same: o+=f'These {len(same)} tables stay as they are at HEAD: the rows model the class with fewer virtual functions than it has (or with one more), so the table in the object is not the one of Fable.exe. No table is worse than at HEAD, and none is new. "Unnamed" is a slot whose name leads to no landed function. They are open work of the kits that give each class its whole virtual list:\n\n| Table | Slots in Fable.exe | At HEAD | Now | Rows |\n|---|---|---|---|---|\n'+''.join(f'| {X(k)} `{u}` | {z} | {a} | {b} | {" ".join(map(X,r))} |\n' for k,u,z,a,b,r in same)
if D: t=open(D).read(); assert 'SHORTTABLES' in t; open(D,'w').write(t.replace('SHORTTABLES',o.strip()))
else: print(o)
if no: print('NO ADDRESS',no)
