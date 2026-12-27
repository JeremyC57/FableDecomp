"""newspell.py KIT : gate step 4 (tracker) ahead of the build: called names that a row of the kit uses now and did not use at HEAD and that no table binds and no PDB name set has (an address would gain a spelling). r/KIT/e/ROW.obj against r/KIT/cmp/ROW.head.obj"""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_cb2_g/rebuild/oracles/'; K=sys.argv[1]; R=L+'r/%s/'%K
B={l.split('\t')[0] for l in open(W+'reloc_bindings.tsv',errors='replace')}|{l.split('\t')[1] for l in open(W+'self_symbols.tsv',errors='replace') if l.count('\t')>1}
P=set()
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for l in open(L+'tt/act2/vt/ghidra_out/%s.tsv'%f,errors='replace'): P|=set(re.findall(r'[?@_]\S+',l))
# own names of landed rows without a self line stand in their Leaf comment
LF=set(re.findall(r'// Leaf: (\S+)',subprocess.run(['grep','-rhoE','^// Leaf: [?]\\S+',S+'wt_cb2_g/rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout))
H={l.split('\t')[2] for l in open(R+'HAND0.tsv') if l.count('\t')>2} if os.path.exists(R+'HAND0.tsv') else set()
def un(o): return set(re.findall(r'\(sec +0\).* (\S+)$',subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout,re.M)) if os.path.exists(o) else None
M={}; IN=set(open(R+'in.txt').read().split())
for a in sorted(IN):
    c=R+'e/%s.cpp'%a; m=re.search(r'#include "\.\./src/compiled/.*_([0-9a-f]{8})\.cpp"',open(c,encoding='latin-1').read()) if os.path.exists(c) else None
    if m and m[1] in IN: continue   # a thin row of a row of the kit: its trial object read HEAD's parent
    o=R+'cc/new/%s.obj'%a; o=o if os.path.exists(o) else R+'e/%s.obj'%a   # 2026-12-26: the object of the present patch; the trial object can be older than the text (0044c6c2)
    n=un(o); h=un(R+'cmp/%s.head.obj'%a)
    if n is None: continue
    for s in n-(h or set())-B-H-P-LF:
        if s[0] in '?@_' and s!='__fltused' and '?A0x' not in s: M.setdefault(s,[]).append(a)
for s,r in sorted(M.items()): print('NEWSPELL',K,s,'in',' '.join(r[:8]),'(%d)'%len(r))
print(K,'new spellings outside tables and PDBs:',len(M))
