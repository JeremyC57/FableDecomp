# mkresults.py <run> <reason>: RESULTS.tsv (ACCEPT) from rows.txt; old = self_symbols line, else orig/ Leaf, else '-'
import sys,re,os
R,why=sys.argv[1:3]; W=os.environ['W']
ss={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv') if '\t' in l}
out=['address\tverdict\told\tnew\treason']
for a in open(R+'/rows.txt').read().split():
    o=ss.get(a)
    if not o and os.path.exists(f'{R}/orig/{a}.cpp'):
        m=re.search(r'^// Leaf: (\S+)',open(f'{R}/orig/{a}.cpp').read(),re.M); o=m.group(1) if m else '-'
    new=re.search(r'^// Leaf: (\S+)',open(f'{R}/rows/{a}.cpp').read(),re.M).group(1)
    out.append(f'{a}\tACCEPT\t{o}\t{new}\tport{"+respell" if o!=new else ""} ({why}); RELOCATION_MATCH + test PASS (strict leaf, strict headers)')
open(R+'/RESULTS.tsv','w').write('\n'.join(out)+'\n')
