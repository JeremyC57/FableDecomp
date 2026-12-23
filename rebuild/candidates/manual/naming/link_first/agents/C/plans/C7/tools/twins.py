"""twins.py: homes whose name is ~_List_base/~list, ~_Rb_tree/~map/~set, clear or erase of a tree / map / set / list: every byte twin in Fable.exe (.text; call targets resolved,
so 'equal' means same instructions and same callees), nearest first"""
import sys,re,struct; sys.path[:0]=['.','pylib']
from base import *
B=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pat=re.compile(r'^\?(\?1|clear@|erase@|_M_erase@)(\?\$)?.*(_List_base|_Rb_tree|\?\$(list|map|set|multimap|multiset)@)')
D={r['addr']:r for r in tsv(ME+'/data/decide.tsv')}; used=collections.defaultdict(set)
for e in IN: used[e['landed_row']].add(e['name_used'])
def body(a,n): return B[a-0x400000:a-0x400000+n]
def norm(a,n):
    b=body(a,n); out=[]; i=0
    while i<n:
        if b[i] in(0xe8,0xe9) and i+5<=n: out.append((b[i],(a+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff)); i+=5
        else: out.append(b[i]); i+=1
    return tuple(out)
import pickle; FX=pickle.load(open(ME+'/data/facts.pkl','rb'))
def flen(a):
    """instruction-wise (objdump) length: to the first ret / tail jump whose next address is 16-aligned or padding"""
    import subprocess
    open(ME+'/tmp/tw.bin','wb').write(body(a,1024))
    d=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--adjust-vma=0x%x'%a,ME+'/tmp/tw.bin'],capture_output=True,text=True).stdout
    for l in d.split('\n'):
        m=re.match(r'\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t?(\w+)?',l)
        if not m: continue
        e=int(m[1],16)+len(m[2].split())
        if m[3] in('ret','jmp') and (e%16==0 or body(e,1)[0] in(0x90,0xcc) ): return e-a
    return 0
def scan(a,span=0x30000):
    A=int(a,16); L=flen(A); N=norm(A,L); tw=[]
    if not L: return 0,[]
    for t in range((A-span)&~15,A+span,16):
        if t!=A and B[t-0x400000]==B[A-0x400000] and flen_ok(t,L) and norm(t,L)==N: tw.append(t)
    return L,sorted(tw,key=lambda t:abs(t-A))
def flen_ok(t,L): return (t+L)%16==0 or body(t+L,1)[0] in(0x90,0xcc)
if __name__=='__main__':
    n=0;k=0
    for a,r in sorted(D.items()):
        names=[x for x in [r['P']]+sorted(used[a]) if pat.match(x)]
        if not names: continue
        n+=1; L,tw=scan(a); k+=bool(tw)
        print(a,L,claim(a) or '',r['side'],r['P'][:170]+('' if tw else '   -- no twin'))
        for t in tw[:4]: h='%08x'%t; print('      twin',h,'%+x'%(t-int(a,16)),claim(h) or '',(D.get(h,{}).get('P') or selfs.get(h,{}).get('symbol','') or '-')[:170])
    print(n,'homes of the kind,',k,'with a twin within 0x30000')
