# mknohdr.py <batchdir> <addr:class:size:ctoraddr> ...: the no-header tailjmp CAIStateGroup Alloc rows (class declared in the row on its RTTI
# direct base's shared header, own members from Ego_r.pdb at the retail offsets under pack(1), opaque where the type is a class).
import sys,os,re,subprocess
W=os.environ['W']; A=os.environ['A']; B=sys.argv[1]
lay={}
for l in open(W+'/ghidra_out/struct_layouts_egor.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=5 and p[0].startswith('CAIStateGroup_'): lay.setdefault(p[0],[]).append((int(p[2]),p[3],p[4]))
r1={l.split('\t')[0]:l.rstrip('\n').split('\t')[6] for l in open(A+'/../agentBEH/R1_CTOR_FLAGS.tsv') if not l.startswith('address')}
def pdbnames(c):
    out=subprocess.run(['python3',A+'/tools/pdb.py',c,'.'],capture_output=True,text=True,env=dict(os.environ)).stdout
    return {l.split()[0]:l.split()[1:] for l in out.splitlines() if l.strip()}
SCAL={'long':('long',4),'ulong':('unsigned long',4),'float':('float',4),'bool':('bool',1),'int':('int',4)}
BASES={
 'CAIStateGroupBase':(['FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS'],['engine/CAIStateGroupBase.h'],'CAIStateGroupBase',0x14,
   'engine/CAIStateGroupBase.h (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch, sizeof 0x14)'),
 'CAIStateGroup_WorkBase<CAIStateGroupBase>':(['FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS'],['engine/CAIStateGroup_WorkBase.h'],
   'CAIStateGroup_WorkBase<CAIStateGroupBase>',0x14,'engine/CAIStateGroup_WorkBase.h (the template over the polymorphic CAIStateGroupBase; no own members, sizeof 0x14)'),
 'CAIStateGroup_GazeAtWork':(['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS',
   'FABLE_RETAIL_CAISTATEGROUP_GAZE','FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE','FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE'],['engine/CAIStateGroup_GazeAtWork.h'],
   'CAIStateGroup_GazeAtWork',0x30,'engine/CAIStateGroup_GazeAtWork.h (its retail FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE branch on CAIStateGroup_Gaze, sizeof 0x30; defines as the landed GazeAtWork Alloc 0x008FDC07)'),
 'CAIStateGroupBehaviourBase':(['FABLE_RETAIL_CCHARSTRING','FABLE_RETAIL_CINTELLIGENTPOINTER','FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS',
   'FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE','FABLE_RETAIL_CCLASS','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CTHING','FABLE_RETAIL_CTCBASE',
   'FABLE_RETAIL_CTCPERCEIVETHING','FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS'],['engine/CThing.h','engine/CAIStateGroupBehaviourBase.h'],'CAIStateGroupBehaviourBase',0x34,
   'engine/CAIStateGroupBehaviourBase.h (its retail FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE branch, sizeof 0x34; preamble after the landed base row 0x009578A0)'),
}
rtti={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>3: rtti[p[1]]=p[3]
spec=[]
for arg in sys.argv[2:]:
    a,C,size,ctor=arg.split(':'); size=int(size,16)
    base=rtti[C].rsplit('@',1)[0]
    defs,incs,bname,bsize,bdesc=BASES[base]
    names=pdbnames(C)
    def has(n): return n in names
    def src(n): return ' + '.join({'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d'}[x.split(':')[0]] for x in names[n])
    ctorn=f'??0{C}@@QAE@XZ'; allocn=f'?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ'
    assert has(ctorn) and has(allocn),(C,'names')
    virt=[]
    upd=[n for n in names if n.startswith(f'?Update@{C}@@')]
    for n in upd:
        acc={'U':'public','M':'protected','E':'private'}[n.split('@@')[1][0]]
        virt.append((acc,'virtual void Update();',n))
    for n in names:
        if n.startswith(f'?IsRunnableLeaf@{C}@@'): virt.append(({'U':'public','M':'protected'}[n.split('@@')[1][0]],'virtual bool IsRunnableLeaf();',n))
        if n.startswith(f'?GetLeafConfrontationSpeech@{C}@@'): virt.append(({'U':'public','M':'protected'}[n.split('@@')[1][0]],'virtual EReactionSpeechType GetLeafConfrontationSpeech() const;',n))
    mem=sorted((o,t,m) for o,t,m in lay.get(C,[]) if m!='_padding_' and o>=bsize)
    lines=[]; off=bsize
    for o,t,m in mem:
        if o>off: lines.append(f'    unsigned char _pad_0x{off:x}[0x{o-off:x}];'.ljust(60)+f'// +0x{off:x}')
        if t in SCAL:
            ct,n=SCAL[t]; lines.append(f'    {ct} {m};'.ljust(60)+f'// +0x{o:x}')
        else:
            nxt=[x[0] for x in mem if x[0]>o]+[size]; n=min(nxt)-o
            known=8 if t.startswith('CIntelligentPointer<') else 12 if t=='C3DVector' else None
            if known: assert known<=n,(C,m); n=known
            lines.append(f'    unsigned char {m}[0x{n:x}];'.ljust(60)+f'// +0x{o:x} {t.replace("_const_"," const")}')
        off=o+n
    if off<size: lines.append(f'    unsigned char _pad_0x{off:x}[0x{size-off:x}];'.ljust(60)+f'// +0x{off:x}')
    eg=[x for x in lay.get(C,[])]; egsize=None
    for l in open(W+'/ghidra_out/struct_layouts_egor.tsv'):
        if l.startswith('@STRUCT\t'+C+'\t'): egsize=int(l.split('\t')[2]); break
    assert egsize==size,(C,egsize,size)
    r1c=r1.get(a,'')
    r1line='    // R1: compiler-generated in Ego_r + FableWin\n' if r1c.startswith('compiler-generated') else ''
    vlines=''.join(f'{acc}:\n    {d}'.ljust(70)+f'// {src(n)} {n}\n' for acc,d,n in virt)
    first_member_off=f'{mem[0][2]}' if mem else None
    asserts=f'FABLE_STATIC_ASSERT(sizeof({C}) == 0x{size:x});\n'+(f'FABLE_STATIC_ASSERT(offsetof({C}, {mem[0][2]}) == 0x{mem[0][0]:x});\n' if mem else '')
    memdesc=('own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment)'
             if mem else 'no own members (Ego_r.pdb sizeof = the base\'s)')
    s=f'''// {C}::Alloc() -- the AI state-group factory: new {C} (operator new 0x00BFEA1A, 0x{size:X} bytes), then a tail jump to the out-of-line default constructor 0x{ctor.upper()} when the block is not null
// Leaf: {allocn}
// Retail: Fable.exe @ 0x{a.upper()}, 22 bytes (/Os: push 0x{size:x} ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: {src(allocn)} {allocn}; push 0x{size:x} = sizeof({C}) (Ego_r.pdb {egsize} bytes);
//   ctor {ctorn} ({src(ctorn)}), the landed row 0x{ctor.upper()} (its // Leaf: is that spelling). R1_CTOR_FLAGS: {r1c}.
// Layout: no engine header models {C}, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base {bname} (ghidra_out/rtti_bases.tsv), from {bdesc}; {memdesc}.
//   Declared: the out-of-line ctor, Alloc{", and the pure-virtual overrides (PDB access)" if virt else ""}. Nothing else is defined.
''' + ''.join(f'#define {d}\n' for d in defs) + '#include <stddef.h>\n#include "fable_compiler.h"\n' + ''.join(f'#include "{i}"\n' for i in incs) + \
f'''#pragma optimize("s",on)
#pragma pack(push, 1)
class {C} : public {bname} {{
public:
{r1line}''' + f'    {C}();'.ljust(70) + f'''// 0x{ctor.upper()}
''' + '    static CAIStateGroupBase* FABLE_FASTCALL Alloc();'.ljust(70) + f'''// 0x{a.upper()}
{vlines}{"public:" if mem else ""}
''' + '\n'.join(lines) + f'''
}};
#pragma pack(pop)
{asserts}
CAIStateGroupBase* FABLE_FASTCALL {C}::Alloc()
{{
    return new {C};
}}
'''
    s=s.replace('\npublic:\n\n}','\n}')
    open(f'{B}/src/{a}.cpp','w').write(s)
    t=f'''#include <cstdio>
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
    open(f'{B}/src/{a}_test.cpp','w').write(t)
    spec.append(f'{a}\t{C}\t22\t{allocn}\t??2@YAPAXI@Z;{ctorn}')
open(B+'/spec.tsv','w').write('\n'.join(spec)+'\n'); print(len(spec),'rows')
