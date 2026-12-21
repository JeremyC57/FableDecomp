#!/usr/bin/env python3
"""vendor_coda.py ADDRLIST... : GEN4 SDK check step (a) for vendor rows: byte matches of GameCODA 2.10 SDK library sections at each address
(libsig_scan.py --libdir coda=<CODA/lib/Win32>, vendor/coda_log/unlinked_matches.tsv). Prints / writes vendor/CODA_HITS.tsv."""
import csv, collections, sys, os
G = os.environ['S'] + '/gen4'
M = collections.defaultdict(list)
for r in csv.DictReader(open(G + '/vendor/coda_log/unlinked_matches.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): M[r['address']].append(r)
addrs = []
for f in sys.argv[1:]:
    for l in open(f).read().splitlines()[1:]:
        if l.strip(): addrs.append(l.split('\t')[0])
hit = [a for a in addrs if a in M]
with open(G + '/vendor/CODA_HITS.tsv', 'w') as o:
    o.write('address\tn_hits\tlength\tcopies\tsymbol\tmember\treloc_ok\treloc_bad\n')
    for a in hit:
        for m in M[a]: o.write('\t'.join([a, str(len(M[a])), m['length'], m['copies'], m['symbol'], m['member'], m['reloc_ok'], m['reloc_bad']]) + '\n')
print('rows', len(addrs), 'with a CODA library byte match', len(hit))
for a in hit[:40]:
    m = M[a][0]; print(a, len(M[a]), m['length'], m['copies'], m['symbol'][:70], m['reloc_ok'], m['reloc_bad'])
