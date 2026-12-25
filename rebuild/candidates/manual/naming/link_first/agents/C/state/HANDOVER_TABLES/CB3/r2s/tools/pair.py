"""pair.py [CTOR...]: fourth step. Fable.exe often has the destructor in line in the deleting destructor (slot 0). VC7.1 does that only when the file that stores the class table also
defines the destructor. For every constructor row whose class has such a slot 0: constructor and destructor go into ONE file (the constructor's); the destructor's row and the deleting
destructor's row become thin rows of it. Accepted only when cl gives both functions as landed, every table right and the deleting destructor with the bytes of Fable.exe. work/fix5/<row>.pkl"""
import os,re,sys,pickle
import ct,clp,edit
S=clp.S; R=clp.R; DB=clp.DB; os.makedirs(R+'fix5',exist_ok=True)
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
def res(a):
    p=S+f'/handsrc/{a}.cpp'
    if os.path.exists(p): return rd(p),'hand'
    for d in ('fix3','fix2'):
        p=R+f'{d}/{a}.pkl'
        if os.path.exists(p):
            z=pickle.load(open(p,'rb'))
            if z.get('text'): return z['text'].replace('\r\n','\n'),d
    return rd(ct.path(a)),'landed'
def split(t):
    """(comment lines on top, the rest)"""
    L=t.split('\n'); i=0
    while i<len(L) and (L[i].startswith('//') or not L[i].strip()): i+=1
    return L[:i],L[i:]
def drop(x,c):
    f=edit.finds(x,c)
    if not f: return x,None
    a,o,e=f[0][:3]; q=x.find(';',e)+1; b=x[o+1:e]; q=q if x[q:q+1]!='\n' else q+1; return x[:a]+x[q:],b
def merge(tc,td,note):
    hc,c=split(tc); hd,d=split(td); cs='\n'.join(c); hdr=[]; body=[]; depth=0
    for l in d:                                      # switches and includes of the destructor's file go in front, unless they are there; the rest behind the constructor
        m=re.match(r'\s*#\s*(\w+)\s*(.*)',l)
        if m and m[1] in('if','ifdef','ifndef'): depth+=1
        if m and depth==0 and m[1]=='define' and '(' not in m[2].split('//')[0]:
            if re.search(r'^\s*#\s*define\s+'+re.escape(m[2].split()[0])+r'\b',cs+'\n'+'\n'.join(hdr),re.M): continue
            hdr.append(l); continue
        if m and depth==0 and m[1]=='include':
            if re.sub(r'\s*//.*','',l).strip() in {re.sub(r'\s*//.*','',x).strip() for x in c+body}: continue
        if m and m[1]=='endif': depth-=1
        body.append(l)
    return [hc+note+hdr+c,body]
def opt(x): return [re.sub(r'\s*//.*','',l).strip() for l in x if re.match(r'\s*#\s*pragma\s+optimize',l)]
def landed(r):
    """the landed object of a destructor that is not in the list, made as mkdb.py makes the others"""
    import subprocess
    o=f'{S}/lanes/LK2/lp4/obj/{r}.obj'
    if os.path.exists(o): return
    w=next(l.rstrip('\n').split('\t') for l in open(S+'/lanes/LK2/lp4/rows.tsv') if l.startswith(r+'\t'))
    subprocess.run(['nice','-n','19','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',S+'/wt_gen/rebuild/src/compiled/'+w[1],o]+w[3].split(),capture_output=True,text=True)
def attempt(c,d,g,tab):
    tc,hc=res(c); td,hd=res(d); cls=DB['self'].get(d,'')[3:].split('@@')[0].split('@')[0] or None
    if '#include "../src/' in td: return None,'the destructor row is a thin row already'
    note=[f"// TU: the destructor 0x{d.upper()} is in the same file. Only then the deleting destructor 0x{g.upper()} beside the class table takes it in line, as Fable.exe has it."]
    head,body=merge(tc,td,note)
    if opt(head)!=opt(body) and opt(body): return None,'the two files have different optimize settings'
    body=[l for l in body if not re.match(r'\s*#\s*pragma\s+optimize',l)]; H='\n'.join(head).rstrip('\n'); B=re.sub(r'\n{3,}','\n\n','\n'.join(body)).strip('\n'); kept={}
    for _ in range(25):
        t=H+'\n\n'+B+'\n'; z=clp.judge(c,t,'pair')
        if z['rc']==0: break
        m=re.search(r"error C2011: '([\w:]+)'",z['msg']) or re.search(r"error C2371: '([\w:]+)'",z['msg'])
        if m:
            n=m[1].split('::')[-1]; B,x=drop(B,n)
            if x is None:                                    # the destructor's file has it from a header, the constructor's file its own: the header goes, the member that is called comes over
                i=next((l for l in B.split('\n') if re.match(r'\s*#\s*include\s*"engine/(\w+_)?'+n+r'\.h"',l)),None)
                if not i or not edit.finds(H,n): return None,'double definition of '+n
                hp=clp.W+'rebuild/include/'+re.search(r'"([^"]+)"',i)[1]; B=B.replace(i+'\n','',1); x=rd(hp)
            kept[n]=x; continue
        m=re.search(r"error C2039: '(~?\w+)' : is not a member of '([\w:]+)'",z['msg'])
        if m and m[2].split('::')[-1] in kept:
            n=m[2].split('::')[-1]; l=[x for x in kept[n].split('\n') if re.search(r'(?<!\w)'+re.escape(m[1])+r'\s*\(',x) and x.split('//')[0].rstrip().endswith(';')]; f=edit.finds(H,n)
            if l and f: o=f[0][1]; H=H[:o+1]+'\npublic:\n'+l[0]+H[o+1:]; continue
        return None,z['msg'][:200]
    else: return None,'too many double definitions'
    if not z['own'].startswith('same') or not all(v.startswith('right') for v in z['tabs'].values()): return None,'constructor: %s %s'%(z['own'],' '.join(v for v in z['tabs'].values() if not v.startswith('right')))
    landed(d); y=clp.judge(d,t,'pair')
    if not y['own'].startswith('same'): return None,'destructor: '+y['own']
    ob=clp.L.Obj(open(f'{R}cl/{d}.pair.obj','rb').read()); gn='??_G'+DB['self'][d][3:].split('@@')[0]+'@@UAEPAXI@Z'; f=clp.func(ob,{gn})
    if not f: return None,'no '+gn
    _,b,rl=f; ret=clp.PE.read(int(g,16),len(b)); m={o+k for o,_,_ in rl for k in range(4)}
    if any(b[i]!=ret[i] for i in range(len(b)) if i not in m): return None,'deleting destructor of %d bytes differs from Fable.exe'%len(b)
    return (t,len(b),gn),''
def main():
    rows=sys.argv[1:] or sorted(f[:8] for f in os.listdir(R+'fix2')); by={v:k for k,v in DB['self'].items()}
    for c in rows:
        m=re.match(r'\?\?0(.*?@@)',DB['self'].get(c,''))
        if not m or os.path.exists(S+f'/handsrc/{c}.cpp'): continue
        T=[x for x in DB['tables'].items() if c in x[1]['emit'] and x[1]['retail'] and (clp.virt.tcls(x[0]) or '').replace('::','@').split('@')[-1]==m[1].split('@')[0]]
        d=next((by[k] for k in ('??1'+m[1]+'UAE@XZ','??1'+m[1]+'MAE@XZ') if k in by),None)
        T=[x for x in T if clp.SELF.get(x[1]['retail'][0],'').startswith('??_G') or clp.PE.read(int(x[1]['retail'][0],16),1)]
        if not T or not d: continue
        g=T[0][1]['retail'][0] if len(T)==1 else next((x[1]['retail'][0] for x in T if any(k in clp.SELF.get(x[1]['retail'][0],'') for k in('??_G','DeletingD'))),None)
        if not g: continue
        b=clp.PE.read(int(g,16),16); call=[int(g,16)+i+5+int.from_bytes(b[i+1:i+5],'little',signed=True) for i in range(11) if b[i]==0xe8]
        if int(d,16) in call: continue                          # slot 0 calls the destructor: one file is not needed
        z,why=attempt(c,d,g,T[0][0])
        if not z: print(c,'PAIR NO',d,g,why[:220],flush=True); continue
        t,n,gn=z; src=ct.path(c).replace('\\','/').split('rebuild/src/')[1]; q='::'.join(reversed(m[1][:-2].split('@'))); k=m[1].split('@')[0]; inc=f'#include "../src/{src}"\n'
        pickle.dump(dict(ok=True,text=t,how='header' if res(c)[1]=='fix3' else 'own class'),open(R+f'fix5/{c}.pkl','wb'))
        hd=[l for l in split(rd(ct.path(d)))[0] if l.strip()]
        pickle.dump(dict(ok=True,of=c,how='thin',text='\n'.join(hd+[f'// TU: Option S thin row (owner ruling 2026-11-24) of 0x{c.upper()}, whose file defines the constructor and this destructor; it has no code of its own.'])+'\n'+inc),open(R+f'fix5/{d}.pkl','wb'))
        pickle.dump(dict(ok=True,of=c,how='thin',text=f"// {q}::`scalar deleting destructor'(unsigned int) -- the compiler's own function of the class: the destructor in line, then operator delete when bit 0 of the flags is set\n// Leaf: {gn}\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x{c.upper()}, whose file stores the class table and defines the destructor 0x{d.upper()}; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{g.upper()}, {n} bytes; slot 0 of the class table. The callees are named by the unit.\n"+inc),open(R+f'fix5/{g}.pkl','wb'))
        print(c,'PAIR with',d,'deleting destructor',g,n,'bytes',flush=True)
main()
