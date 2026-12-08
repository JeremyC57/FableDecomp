# xcheck.py <obj> <leaf> [sym=addr ...]: every relocation symbol of the leaf: in a PDB name set (Ego_r / FableWin / Ego_d carved), its
# retail address (reloc_bindings.tsv, or the sym=addr hints), and whether the landed row at that address defines it (// Leaf: prefix or
# self_symbols.tsv). Literals (??_C@, __real@) are listed apart.
import sys,os,glob,subprocess,re
W=os.environ['W']; obj,leaf=sys.argv[1:3]; hint=dict(x.split('=') for x in sys.argv[3:])
r=subprocess.run(['llvm-objdump','-dr','--disassemble-symbols='+leaf,obj],capture_output=True,text=True).stdout
syms=[]
for x in r.splitlines():
    if 'IMAGE_REL_I386' in x.upper():
        s=x.split()[-1]
        if s not in syms: syms.append(s)
pdb={}
for n in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    pdb[n]=set(l.rstrip('\n').split('\t')[-1] for l in open(f'{W}/ghidra_out/{n}.tsv'))
bind={}
for l in open(f'{W}/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: bind.setdefault(p[0],set()).add(p[1])
selfs={}
for l in open(f'{W}/rebuild/oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2 and p[1]: selfs[p[0]]=p[1]
bad=0
for s in syms:
    if s.startswith('??_C@') or s.startswith('__real@'): print('  LIT',s); continue
    inp=[k[:4] for k in pdb if s in pdb[k]]
    addrs=sorted(bind.get(s,set()))
    if s in hint: addrs=[hint[s]]
    st=[]
    for a in addrs:
        fs=glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp')
        lf=''
        for f in fs:
            m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
            if m: lf=m.group(1)
        ok = (selfs.get(a)==s) or (lf and s.startswith(lf))
        st.append(f'{a}:{"DEF" if ok else ("landed" if fs else "unlanded")}')
    good=bool(inp) and len(addrs)==1 and 'DEF' in st[0]
    bad+=not good
    print('  OK ' if good else '  ?? ',s,'pdb='+(','.join(inp) or 'NONE'),' '.join(st) or 'NOBIND')
print('XCHECK',os.path.basename(obj),'OK' if not bad else f'{bad} to review')
