# mkinl.py <batchdir> <addr>...: R1 implicit-ctor rows for the `inline` CAIStateGroup Allocs that have an engine header.
# Picks the preamble (#define / #include lines before the class header) of the landed includer with the fewest defines whose
# preprocessed class declares no default ctor and declares Alloc, then clang-checks the row. Writes src/<a>.cpp, _test.cpp, spec.tsv lines.
import sys,os,re,subprocess,glob
A=os.environ['A']; W=os.environ['W']; INC=W+'/rebuild/include'; EXE=os.environ['FABLE_EXE']
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
r1={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(A+'/../agentBEH/R1_CTOR_FLAGS.tsv')}
names={}
for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv'):
    p=l.split('\t'); names[p[0]]=p[1]
CL=['clang++','-m32','-target','i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-w','-isystem',os.environ['S']+'/wine/vc71rtm/include','-I',A+'/HEADERS','-I',INC]
def pdbsrc(n,C):
    out=subprocess.run(['python3',A+'/tools/pdb.py',C,'.'],capture_output=True,text=True,env=dict(os.environ)).stdout
    for l in out.splitlines():
        p=l.split()
        if p and p[0]==n: return ' + '.join(sorted({ {'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d'}[x.split(':')[0]] for x in p[1:]}))
    return 'NONE'
B=sys.argv[1]; os.makedirs(B+'/src',exist_ok=True)
spec=open(B+'/spec.tsv','a')
for a in sys.argv[2:]:
    r=pool[a]; C=r[2]; n=int(r[1]); h=r[11]; size=int(r[12],16) if r[12] else None
    d=subprocess.run(['objdump','-d','-M','intel',f'--start-address=0x{a}',f'--stop-address=0x{int(a,16)+n:x}',EXE],capture_output=True,text=True).stdout
    ins=[x.split('\t')[-1].strip() for x in d.splitlines() if re.match(r'\s+[0-9a-f]+:\t',x)]
    psize=int(re.search(r'push\s+0x([0-9a-f]+)',' '.join(ins)).group(1),16)
    base=[t for t in re.findall(r'call\s+0x([0-9a-f]+)',' '.join(ins)) if t!='bfea1a'][0].zfill(8)
    vt=re.search(r'mov\s+DWORD PTR \[esi\],0x([0-9a-f]+)',' '.join(ins)).group(1).zfill(8)
    bname=names[base]; B0=bname.split('::')[0]
    assert r1[a][6].startswith('compiler-generated'),a
    assert size is None or size==psize,(a,size,psize)
    hb=os.path.basename(h)
    fs=subprocess.run(['grep','-rl',f'#include "{h}"',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
    cands=[]
    for f in fs:
        t=open(f,errors='replace').read(); pre=[]
        for l in t.splitlines():
            if l.startswith('#include "'+h+'"'): break
            if re.match(r'#define FABLE_\w+\s*$',l) or re.match(r'#include [<"]',l): pre.append(l.strip())
        cands.append((sum(x.startswith('#define') for x in pre),f,pre))
    cands.sort()
    base_d=['#define FABLE_RETAIL_CAISTATEGROUPBASE','#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS']+['#define '+x for x in os.environ.get('EXTRA_DEFS','').split(',') if x]
    ok=None; seen=set(); tries=[]
    for nd,f,pre in cands+[(0,'-',[])]:
        key=tuple(pre)
        if key in seen: continue
        seen.add(key)
        P=[x for x in base_d if x not in pre]+pre
        for extra in ([],['#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC']):
            PP=P+[x for x in extra if x not in P]
            body='\n'.join(PP)+f'\n#include "{h}"\n'
            o=subprocess.run(CL+['-E','-P','-x','c++','-'],input=body,capture_output=True,text=True).stdout
            m=re.search(r'class '+re.escape(C)+r'\s*:[^{]*\{',o)
            if not m: tries.append((os.path.basename(f),'nohead')); continue
            # class body up to the matching close
            i=m.end(); dep=1
            while dep and i<len(o):
                dep+= {'{':1,'}':-1}.get(o[i],0); i+=1
            cb=o[m.end():i]
            nct=len(re.findall(r'(?<![\w~:])'+re.escape(C)+r'\s*\(\s*\)\s*;',cb)); nal=len(re.findall(r'\bAlloc\s*\(\s*\)\s*;',cb))
            if nct or nal!=1: tries.append((os.path.basename(f),f'ctor={nct} alloc={nal}')); continue
            row=body+f'\nCAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()\n{{\n    return new {C};\n}}\n'
            e=subprocess.run(CL+['-fsyntax-only','-x','c++','-'],input=row,capture_output=True,text=True)
            if e.returncode or 'error' in e.stderr: tries.append((os.path.basename(f),'clang:'+e.stderr.split('error:')[1][:80] if 'error:' in e.stderr else 'clang')); continue
            ok=(f,PP); break
        if ok: break
    if not ok: print('NOFORM',a,C,tries[:4]); continue
    f,PP=ok
    def classtext(P):
        o=subprocess.run(CL+['-E','-P','-x','c++','-'],input='\n'.join(P)+f'\n#include "{h}"\n',capture_output=True,text=True).stdout
        out=[]
        for K in (C,B0,'CAIStateGroupBase','CBaseClass'):
            m=re.search(r'(class|struct) '+re.escape(K)+r'\s*(:[^{;]*)?\{',o)
            if not m: out.append(None); continue
            i=m.end(); dep=1
            while dep and i<len(o):
                dep+= {'{':1,'}':-1}.get(o[i],0); i+=1
            out.append(o[m.start():i])
        return out
    def clangok(P):
        row='\n'.join(P)+f'\n#include "{h}"\nCAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()\n{{\n    return new {C};\n}}\n'
        e=subprocess.run(CL+['-fsyntax-only','-x','c++','-'],input=row,capture_output=True,text=True)
        return not e.returncode and 'error' not in e.stderr
    ref=classtext(PP); k=len(PP)-1
    while k>=0:
        T=PP[:k]+PP[k+1:]
        if PP[k] not in base_d and classtext(T)==ref and clangok(T): PP=T
        k-=1
    allocn=f'?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ'
    pre_note=(f'the landed includer {os.path.basename(f)}, minimised (each dropped line leaves the preprocessed class unchanged)' if f!='-' else 'the base macros')
    src=f'''// {C}::Alloc() -- the AI state-group factory: new {C} (operator new 0x00BFEA1A, 0x{psize:X} bytes) with its compiler-generated default constructor inlined: {bname} 0x{base.upper()}, then the {C} vftable 0x{vt.upper()}
// Leaf: {allocn}
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x{a.upper()}, {n} bytes (/Os: push esi ; push 0x{psize:x} ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call {bname} ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: {pdbsrc(allocn,C)} {allocn}; push 0x{psize:x} = sizeof({C}) (Ego_r.pdb, header assert); vftable 0x{vt.upper()} (RTTI .?AV{C}@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark {C}'s default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new {C}` inlines the implicit one, as retail does. Preamble: {pre_note}.
'''+'\n'.join(PP)+f'''
#include "{h}"

CAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()
{{
    return new {C};
}}
'''
    open(f'{B}/src/{a}.cpp','w').write(src)
    tst=f'''#include <cstdio>
// Behaviour of {C}::Alloc: a new object of sizeof 0x{psize:x} whose base constructor ran and whose own vftable is in place, or null.
struct Base {{ int m_set; Base() : m_set(7) {{}} virtual ~Base() {{}} virtual int Kind() const {{ return 0; }} }};
struct D : Base {{ virtual int Kind() const {{ return 1; }} char pad[0x{psize-8:x}]; }};
static Base* Alloc() {{ return new D; }}
int main()
{{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0x{psize:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
    open(f'{B}/src/{a}_test.cpp','w').write(tst)
    spec.write(f'{a}\t{C}\t{n}\t{allocn}\t??2@YAPAXI@Z;??0{B0}@@QAE@XZ;??_7{C}@@6B@\t{vt}\n')
    print('OK',a,C,os.path.basename(f),len(PP))
