import sys,re,os
W=os.environ['W']
sets={'egor':'ghidra_out/egor_pdb_names.tsv','fablewin':'ghidra_out/fablewin_pdb_names.tsv','egod_pdb':'ghidra_out/egod_pdb_names.tsv','egod_carved':'ghidra_out/egod_carved_names.tsv','egod_func':'ghidra_out/egod_pdb_func_names.tsv','census_self':'rebuild/oracles/self_symbols.tsv','census_bind':'rebuild/oracles/reloc_bindings.tsv','descr':'rebuild/oracles/descriptive_names.tsv'}
txt={k:open(os.path.join(W,v),errors='replace').read() for k,v in sets.items()}
# kit, container dtor symbol
for line in open(sys.argv[1]):
    kit,addr,sym=line.split()
    m=re.match(r'\?\?1\?\$(map|set|multimap|multiset)@(.*)@std@@QAE@XZ$',sym)
    kind,args=m.group(1),m.group(2)
    out=[]
    for ck in ('map','multimap','set','multiset','_Rb_tree','hash_map'):
        pat='?$'+ck+'@'+args
        cnt={k:t.count(pat) for k,t in txt.items()}
        cnt={k:v for k,v in cnt.items() if v}
        if cnt: out.append(ck+':'+','.join('%s=%d'%kv for kv in cnt.items()))
    print(kit,addr,kind,' | '.join(out))
