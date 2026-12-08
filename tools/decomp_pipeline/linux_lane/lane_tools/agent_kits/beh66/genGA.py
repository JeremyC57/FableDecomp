# genGA.py <run> <addr>...: CCreatureAction ??_G rows on the R48-3 form (unnamed-namespace helper `new C(source)` through the implicit copy ctor),
# with the #define / #include block of the class's landed Clone row (self_symbols ?Clone@<C>@@); prints addr class clone-row
import sys,os,re,glob
A=os.environ['A']; W=os.environ['W']; R=sys.argv[1]; run=os.path.basename(R)
ss={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: ss.setdefault(q[0],q[1])
inv={}
for a,s in ss.items(): inv.setdefault(s,a)
G=W+'/ghidra_out/'; sets={}
for k,f,c in (('Ego_r',G+'egor_pdb_names.tsv',1),('FableWin',G+'fablewin_pdb_names.tsv',1),('Ego_d carved',G+'egod_carved_names.tsv',0)):
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c: sets.setdefault(q[c],[]).append((k,q[0] if c==1 else ''))
vft={}
if os.path.exists(A+'/scratch/vft.tsv'):
    for l in open(A+'/scratch/vft.tsv'): q=l.split(); vft[q[0]]=q[1]
for a in sys.argv[2:]:
    s=ss[a]; C=re.match(r'\?(CCreatureAction_\w+?)_scalar_deleting_destructor@@',s).group(1)
    cl=[x for x in ss.values() if x.startswith(f'?Clone@{C}@@')]
    ca=inv[cl[0]] if cl else None
    ov=dict(x.split(':') for x in os.environ.get('SRCROW','').split())
    src_addr=ov.get(a,ca)
    src=open(glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{src_addr}.cpp')[0]).read() if src_addr else None
    blk='\n'.join(l for l in src.split('\n') if l.startswith('#define') or l.startswith('#include')) if src else '??'
    g=f'??_G{C}@@UAEPAXI@Z'; ps=sets.get(g,[])
    nm=' + '.join(f'{k} 0x{v.upper()}' if v else k for k,v in ps)
    one='one PDB, used as proven' if len(ps)==1 else 'two PDBs'
    cc=f'??0{C}@@QAE@ABV0@@Z'; ccs=' + '.join(k for k,v in sets.get(cc,[])) or 'no PDB set'
    dsrc='the Clone row\'s' if src_addr==ca else 'those of the shared-header ctor row 0x'+src_addr.upper()+' (the Clone row models the class locally)'
    short=C.replace('CCreatureAction_','')
    row=f'''// {C}::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~{C}
//   (CCombatActionBase::~CCombatActionBase 0x0062E900 or the base chain's destructor, expanded) then operator delete when bit 0 of the flags is set; returns this
// Leaf: {g}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}. Identity: slot 0 of vftable 0x{vft.get(a,'?').upper()} (RTTI .?AV{C}@@).
// Name: {nm} ({one}) {g}.
// Port + respell (agent BEH55, 2026-12-07, run {run}; landing beh48 ruling R48-3): was the made-up free __fastcall {s} over a row-local struct;
//   now the member the compiler emits for the shared header class. Retail keeps this class's constructors out of line, so the row invents no inline
//   ctor: the unnamed-namespace helper copy-constructs through the implicit copy constructor ({cc}, {ccs}; the landed Clone row 0x{(ca or '?').upper()}
//   expands the same), whose vtable store emits the vtable and this ??_G (the helper is internal, no address). Defines and includes: {dsrc}.
{blk}

namespace {{
CCreatureActionBase* Emit{short}DeletingDestructor(const {C}& source)
{{
    return new {C}(source);
}}
}}
'''
    os.makedirs(R+'/rows',exist_ok=True); open(f'{R}/rows/{a}.cpp','w').write(row)
    print(a,C,'clone',ca,'gsets',[k for k,v in ps],'cc',ccs)
