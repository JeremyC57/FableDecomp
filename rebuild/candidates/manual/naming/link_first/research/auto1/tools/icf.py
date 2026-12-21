#!/usr/bin/env python3
"""icf.py USHAPE.tsv OUT.tsv : for each split row, is the self spelling a PDB name, and is a caller spelling a different PDB name?
Both proven and different = two retail functions at one address (identical-COMDAT folding by /OPT:ICF): no rename fixes it."""
import csv, json, collections, sys, os
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W = S + '/wt_gen4'
src, dst = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
sys.path.insert(0, W + '/tools/decomp_pipeline'); os.chdir(W)
import naming_status as NS
ps = NS.pdb_sets()
bk = {t['addr']: t['bucket'] for t in json.load(open(S + '/fz2/work/targets.json'))}
c = collections.Counter(); out = open(dst, 'w'); out.write('address\tbucket\tstatus\tself_pdb\tcaller_pdb\tn_caller_pdb\n')
for r in csv.DictReader(open(src), delimiter='\t'):
    sp = [x for x in r['spellings'].split(' | ') if x]
    sp_pdb = [x for x in sp if x in ps or NS.norm(x) in ps]
    sp_ = r['self'] in ps or NS.norm(r['self']) in ps
    k = ('y' if sp_ else 'n', 'y' if sp_pdb else 'n')
    c[(bk.get(r['address'], '-'),) + k] += 1
    out.write('\t'.join([r['address'], bk.get(r['address'], '-'), r['status'], k[0], k[1], str(len(sp_pdb))]) + '\n')
for k, v in sorted(c.items()): print(k, v)
