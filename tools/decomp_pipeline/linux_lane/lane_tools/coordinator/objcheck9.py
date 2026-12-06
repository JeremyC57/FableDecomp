# usage: objcheck9.py payload.json lvw_dir [extra_self_symbols.tsv]  -- leaf defined + PDB; undefined externals and every .rdata reloc
# target (vftables incl. base ones) must be PDB-set / bound / landed self / ??_G ??_E ??_R / local (ruling 9)
import json,subprocess,glob,re,sys
auth=json.load(open(sys.argv[1]))['result']['authored']; W=sys.argv[2]
pdb=set()
for f in ('egor_pdb_names','fablewin_pdb_names','egod_carved_names'):
    for l in open(f'ghidra_out/{f}.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: pdb.add(q[1])
ok=set(l.split('\t')[0] for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:])
for p in ['rebuild/oracles/self_symbols.tsv']+sys.argv[3:]:
    ok|=set(l.split('\t')[1] for l in open(p).read().splitlines()[1:] if l.count('\t')>=1)
bad=0
for e in auth:
    a=e['address'].lower().replace('0x',''); o=glob.glob(f'{W}/**/{a}.obj',recursive=True)[0]
    nm=subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout
    und=[l.split()[-1] for l in nm.splitlines() if ' U ' in l]; dfn={l.split()[-1] for l in nm.splitlines() if re.search(r' [TtDdRrBbW] ',l)}
    iss=[] if (e['leaf'] in dfn and e['leaf'] in pdb) else ['leaf:'+e['leaf'][:70]]
    pre=('??2','??3','_','??_G','??_E','??_R')
    iss+=['U:'+u[:90] for u in und if not u.startswith(pre) and u not in pdb and u not in ok]
    sec=None; vt=set()
    for l in subprocess.run(['llvm-objdump','-r',o],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'RELOCATION RECORDS FOR \[(.*)\]',l)
        if m: sec=m.group(1); continue
        if sec and sec.startswith('.rdata') and 'DIR32' in l:
            t=l.split()[-1]
            if not t.startswith(pre) and t not in pdb and t not in ok and t not in dfn: vt.add(t)
    iss+=['VT:'+t[:90] for t in sorted(vt)]
    if iss: bad+=1; print(a,iss)
print('objcheck bad',bad,'of',len(auth))
