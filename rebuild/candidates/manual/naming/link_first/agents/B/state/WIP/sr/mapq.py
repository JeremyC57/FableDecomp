#!/usr/bin/env python3
"""mapq.py ADDR... | mapq.py ROWS.tsv : the symbol map's line for each address (scratch only, PDB-derived)"""
import csv,gzip,glob,os,sys,pickle
C='/opt/fable_lane/sr/.map.pkl'; F=sorted(glob.glob('/opt/fable_lane/codex_review/symbol_map/out/map_part*.tsv.gz'))
if os.path.exists(C) and os.path.getmtime(C)>max(map(os.path.getmtime,F)): M=pickle.load(open(C,'rb'))
else:
    M={r['address']:r for f in F for r in csv.DictReader(gzip.open(f,'rt'),delimiter='\t')}; pickle.dump(M,open(C,'wb'))
a=sys.argv[1:]
if a and os.path.isfile(a[0]): a=[r['address'] for r in csv.DictReader(open(a[0]),delimiter='\t')]
for x in a:
    r=M.get(x.lower().replace('0x','')); print(x, 'not in map' if not r else '\t'.join([r['tier'],r['sources'],r['name'] or '-',r['tracker_status'],r['conflict'] or '']))
