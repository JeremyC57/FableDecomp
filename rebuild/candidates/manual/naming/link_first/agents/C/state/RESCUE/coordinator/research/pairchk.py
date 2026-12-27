"""pairchk.py DIR... : STOP on a landed-row name of a std::pair destructor that stands in no PDB name set (EXTRA_RULES, 0x00A3F470)"""
import os,re,sys
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'; P=''.join(open(W+'ghidra_out/'+f,errors='replace').read() for f in ('fablewin_pdb_names.tsv','egor_pdb_names.tsv','egod_carved_names.tsv')); H=open(W+'rebuild/oracles/self_symbols.tsv').read(); n=0
for r in sys.argv[1:]:
    for p,_,fs in os.walk(r):
        for f in fs:
            if not f.endswith('.cpp') or f.endswith('_test.cpp'): continue
            for y in re.findall(r'^// Leaf:\s*(\?\?1\?\$pair@\S+)',open(os.path.join(p,f),errors='replace').read(),re.M):
                n+=1
                if y+'\n' not in P and y+'\t' not in P: print('landed so at HEAD' if y in H else 'STOP ~pair WITHOUT PDB RECORD',f[-12:-4],y)
print('~pair names',n)
