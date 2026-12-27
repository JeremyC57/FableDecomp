"""oraedit.py KIT : extra/KIT/ORACLE_EDITS.tsv: rows whose catalog name (auto-re-candidates.tsv) is a stand-in by the tracker's own pattern although the kit gives (or the row has) a name of the PDBs; new catalog name = the demangled one, short"""
import sys,re,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; R=f'{L}/r/{K}/'; G=S+'/wt_cb2_g'
src=open(G+'/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4b/tproc/ns_tip.py').read(); m=re.search(r'(?ms)^CAT_STANDIN *= *(re\.compile\(.*?\))\n(?=\S)',src); P=eval(m[1])
cat={q[0]:q[1] for l in open(G+'/rebuild/oracles/auto-re-candidates.tsv') for q in [l.split('\t')] if len(q)>1}
slf={q[0]:q[1] for l in open(G+'/rebuild/oracles/self_symbols.tsv') for q in [l.split('\t')] if len(q)>1}
ren=dict(l.rstrip('\n').split('=',1) for l in open(R+'ren.txt')) if os.path.exists(R+'ren.txt') else {}
pdb=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open('/home/user/FableDecomp/ghidra_out/'+f,errors='replace'): pdb.update(l.rstrip('\n').split('\t')[:2])
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
for _n in pdbraw.N: pdb.update(pdbraw.pub(_n))
o=['address\tfield\told\tnew']
for a in open(R+'all.txt').read().split():
    n=ren.get(a) or slf.get(a,''); c=cat.get(a)
    if not c or not P.search(c) or n not in pdb: continue
    u=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type','--no-variable-type',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    u=re.sub(r'\b(class|struct|enum|union) ','',u); u=re.sub(r', ?std::allocator<[^<>]*(<[^<>]*(<[^<>]*>)?[^<>]*>)?[^<>]*>','',u); d=0
    for i in range(len(u)-1,-1,-1):   # cut the argument list
        if u[i]==')': d+=1
        if u[i]=='(':
            d-=1
            if d==0: u=u[:i]; break
    u=u.replace('scalar deleting dtor','scalar deleting destructor').replace("`","`").strip(); o.append(f'{a}\tname\t{c}\t{u}')
print('\n'.join(o))
if len(o)>1:
    p=f'{L}/extra/{K}/ORACLE_EDITS.tsv'
    if '-w' in sys.argv: os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write('\n'.join(o)+'\n')
