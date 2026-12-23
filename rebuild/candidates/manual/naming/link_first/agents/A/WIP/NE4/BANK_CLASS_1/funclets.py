"""funclets.py : funclets.tsv (unwind row, parent) of the rows in changed.tsv, from the tree"""
import os,re,glob
E=os.environ['KEEP']+'/BANK_CLASS_1/'; ch={l.split('\t')[0] for l in open(E+'changed.tsv')}; F=set(); O=set()
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    t=open(f,errors='replace').read(); a=f[-12:-4]
    for m in re.findall(r'#include "(?:\.\./)*(?:src/)?compiled/[^"]*_([0-9a-f]{8})\.cpp"',t):
        if m in ch and a not in ch: (F if a.startswith('012') else O).add((a,m))
open(E+'funclets.tsv','w').write(''.join('%s %s\n'%x for x in sorted(F))); print(len(F),'funclets; other thin rows:',sorted(O))
