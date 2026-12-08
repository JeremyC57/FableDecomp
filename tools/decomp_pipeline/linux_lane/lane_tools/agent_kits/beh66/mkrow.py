# mkrow.py <batchdir> <addr> <DEFINE,DEFINE,...> [header-note]: writes src/<addr>.cpp, src/<addr>_test.cpp and appends spec.tsv (tailjmp AI state groups).
import sys,os,re,subprocess
W=os.environ['W']; EXE=os.environ['FABLE_EXE']; A=os.environ['A']
d,a,defs=sys.argv[1:4]; note=sys.argv[4] if len(sys.argv)>4 else ''
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
r=pool[a]; n=int(r[1]); cls=r[2]; hdr=r[11]
dis=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
ins=[l.split('\t')[-1].strip() for l in dis.splitlines() if re.match(r'\s+[0-9a-f]+:\t',l)]
assert n in (22,25) and ins[0].startswith('push') and ins[1]=='call   0xbfea1a' and ins[6].startswith('jmp'),ins
size=int(ins[0].split()[-1],16); ctor=ins[6].split()[-1][2:].zfill(8).upper()
def sets(sym):
    p=subprocess.run(['python3',A+'/tools/pdb.py',cls,re.escape(sym)],capture_output=True,text=True,env=os.environ).stdout
    for l in p.splitlines():
        if l.split(' ')[0]==sym:
            s=[x.split(':')[0] for x in l.split(' ')[1:]]
            nm=[{'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d.pdb'}[x] for x in s]
            return ' + '.join(nm)+('' if len(nm)>1 else ' (one PDB)')
    return 'NONE'
leaf=f'?Alloc@{cls}@@SIPAVCAIStateGroupBase@@XZ'; cs=f'??0{cls}@@QAE@XZ'
ls=sets(leaf); cts=sets(cs); assert ls!='NONE' and cts!='NONE',(ls,cts)
A_=a.upper()
src=f'''// {cls}::Alloc() -- the AI state-group factory: new {cls} (operator new 0x00BFEA1A, 0x{size:x} bytes), then a tail jump to the out-of-line default constructor 0x{ctor} when the block is not null
// Leaf: {leaf}
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x{A_}, {n} bytes. Identity: {ls} {leaf}; push 0x{size:x} = sizeof({cls}) (Ego_r.pdb, header assert);
//   ctor {cs} ({cts}), the landed row 0x{ctor}.{(chr(10)+'// '+note) if note else ''}
'''+''.join(f'#define {x}\n' for x in defs.split(',') if x)+''.join(f'#include "{x.split("|")[0]}"'+(f'      // {x.split("|")[1]}' if '|' in x else '')+'\n' for x in os.environ.get('EXTRA_INC','').split(';') if x)+f'''#include "{hdr}"

CAIStateGroupBase* FABLE_FASTCALL {cls}::Alloc()
{{
    return new {cls};
}}
'''
tst=f'''#include <cstdio>
static int g_ctor = 0;
struct Base {{ virtual ~Base() {{}} }};
struct D : Base {{ D() {{ ++g_ctor; }} char pad[0x{size-4:x}]; }};
static Base* Alloc() {{ return new D; }}
int main()
{{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x{size:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
os.makedirs(d+'/src',exist_ok=True)
open(f'{d}/src/{a}.cpp','w').write(src); open(f'{d}/src/{a}_test.cpp','w').write(tst)
sp=d+'/spec.tsv'; old=open(sp).read() if os.path.exists(sp) else ''
old='\n'.join(l for l in old.splitlines() if l and not l.startswith(a))
open(sp,'w').write((old+'\n' if old else '')+f'{a}\t{cls}\t{n}\t{leaf}\n')
print(a,cls,hex(size),ctor,ls,'|',cts)
