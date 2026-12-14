#!/usr/bin/env python3
# purity_check.py PURITY.tsv : crawl/purity.py's grade of each listed row source (includes resolved in the tree this runs in; run from the
# repo root) must equal the expected grade (columns address source purity). Exit 1 on any difference.
import sys, csv
sys.path.insert(0, 'tools/decomp_pipeline/crawl'); sys.dont_write_bytecode = True
import purity
bad = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    g = purity.classify(open(r['source'], encoding='utf-8', errors='ignore').read()); ok = g == r['purity']; bad += not ok
    print(r['address'], g, 'expected', r['purity'], 'OK' if ok else 'BAD')
sys.exit(1 if bad else 0)
