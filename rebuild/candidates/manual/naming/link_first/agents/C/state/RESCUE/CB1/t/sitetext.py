"""sitetext.py KIT FOLDER: README section for kitfiles/LEAFEQ_SITE.tsv, one table per function: every call of a list destructor in the function's unwind code (address in Fable.exe, target, name), and the unwind rows that need the lines"""
import os,re,sys,glob,struct,subprocess
L=os.environ['L']; W=os.environ['W']; KT=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'
def text(k,F):
    f=L+'/k/%s/kitfiles/LEAFEQ_SITE.tsv'%k
    if not os.path.exists(f): return ''
    H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/'; par={}; J={}; heads={}
    for l in open(L+'/pm/eht_%s/info.txt'%k):
        m=re.match(r'LEAFEQ_SITE (\w{8}) section (\d+) \+0x([0-9a-f]+): (\S+) -> (\S+), retail 0x(\w{8}); elsewhere (\S+), at HEAD (.*)',l)
        if not m: continue
        u=m[1]; t=open(glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(u[:2],u[2:4],u))[0],encoding='latin-1').read()
        p=re.findall(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t)[-1]; o=re.search(r'\+0x([0-9a-f]+) of the parent',re.sub(r'\n// *',' ',t)) or re.search(r'funclet block offset 0x([0-9a-f]+)',t)
        va=int(u,16)+int(m[3],16)-(int(o[1],16) if o else 0)
        par.setdefault(p,set()).add(u); J.setdefault(p,{})[va]=(m[6],m[5],m[4]); heads.setdefault(p,set()).add((m[4],m[8].strip(),m[7]))
    d=lambda n: re.sub(r'^public: (virtual )?|^protected: (virtual )?|__thiscall ','',n)
    cnt={}
    for l in open(f): cnt[l.split('\t')[0]]=cnt.get(l.split('\t')[0],0)+1
    units={}
    for l in open(L+'/k/%s/model.tsv'%k):
        u=l.split('\t')[0].strip()
        if re.match('01[0-9a-f]{6}$',u): units.setdefault(re.findall(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(u[:2],u[2:4],u))[0],encoding='latin-1').read())[-1],[]).append(u)
    dn={x[1]:first(x[0]) for v in J.values() for x in v.values()}; dn.update({x[2]:dn.get(x[2],'`%s`'%x[2]) for v in heads.values() for x in v})
    new={}; 
    for l in open(L+'/k/%s/HAND.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[0]==q[3]: new[q[0]]=q[2]
    n=sum(1 for _ in open(f))-1; out=[]
    out.append('LEAFEQ_SITE.tsv has %d lines for %d unwind rows of %d functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the %d lines are %d places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.'%(n,sum(map(len,par.values())),len(par),n,sum(map(len,J.values()))))
    for p in sorted(par):
        h=['`%s`%s'%(a,' (at HEAD the name of %s)'%b.upper().replace('0X','0x') if b.startswith('0x') else '') for a,b,_ in sorted(heads[p])]
        R={}   # the whole unwind block: the jump that ends each unwind row of the function
        for u in units.get(p,[]):
            b=raw(int(u,16),24)
            for i in range(19):
                if b[i]==0xe9:
                    y=(int(u,16)+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
                    if 0x401000<=y<0x1240000: R[int(u,16)+i]='%08x'%y; break
        for va,(tg,_,_) in J[p].items():
            z=R.pop(va-1,tg); assert z==tg,(p,hex(va),z,tg); R[va-1]=tg
        out.append('**0x%s, %s.** Name at HEAD: %s.\n\n| Order | Jump at | goes to | the destructor | named in the file |\n|---|---|---|---|---|\n%s\n| | the unwind rows, each with its number of lines | %s | | |'%(p.upper(),first(p),', '.join(dict.fromkeys(h)),
          '\n'.join('| %d | 0x%08X | 0x%s | `%s` | %s |'%(i+1,va,R[va].upper(),first(R[va]),'yes' if va+1 in J[p] else 'no') for i,va in enumerate(sorted(R))),', '.join('0x%s: %d'%(u.upper(),cnt[u]) for u in sorted(par[p]))))
    return '\n\n'.join(out)
def raw(va,n):
    d=EXE; pe=struct.unpack_from('<I',d,0x3c)[0]; k,op=struct.unpack_from('<H',d,pe+6)[0],struct.unpack_from('<H',d,pe+20)[0]; r=va-0x400000
    for i in range(k):
        _,v,rs,rp=struct.unpack_from('<IIII',d,pe+24+op+40*i+8)
        if v<=r<v+rs: return d[rp+r-v:rp+r-v+n]
EXE=open(os.environ['FABLE_EXE'],'rb').read()
def first(a):
    """the name in the first line of the row's new source, from any kit folder, else HEAD's"""
    for g in [L+'/v12/%s/src/%s.cpp'%(x,a) for x in ('pk2','pk3','pkl2','pkl','rv','pk5','pkl3','sal')]+glob.glob(glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)):
        if os.path.exists(g):
            x=open(g,encoding='latin-1').readline().strip()[3:]; return re.sub(r'\(.*','',x.split(' -- ')[0]).strip()
    return ''
if __name__=='__main__':
    print(text(*sys.argv[1:3])[:3000])
