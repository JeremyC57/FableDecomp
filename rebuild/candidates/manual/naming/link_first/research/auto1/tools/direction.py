#!/usr/bin/env python3
"""direction.py TIER.tsv OUT.tsv : naming-direction check the gate does not make (AUTO1 run 2). For every generator row (tier.py output):
is the HEAD self a PDB-set spelling, is the caller spelling X one, and does the symbol map name the address (tier, name)?
verdict: ok_pdb       X is a PDB-set spelling (the self takes a proven name)
         ok_same      self and X both non-PDB, no map name (descriptive / best guess; nothing proven is replaced)
         BAD_self_pdb the HEAD self is a PDB-set spelling, no other address holds it, and X is not one: the respell puts an unproven
                      spelling over a PDB one (the callers are wrong; hand work)
         BAD_twin_self_pdb  the same, but another open row carries the same PDB self (one of the two is the home): an agent decides
         ok_label_elsewhere the HEAD self is a PDB-set spelling whose proven home is another address (symbol map P1-P3 or an agree_pdb
                      self): a propagated label, so taking the caller spelling is right (PB1_TOKRESP_2, ruling b8b2bf130d)
         BAD_map      the symbol map names the address (P1-P3) with another spelling than X
         BAD_third_pdb  a third caller spelling is the tracker's PDB spelling: the self must take that one, not X
         both_pdb     self and X are different PDB-set spellings (two retail names at one address: ruling)
Reads the repo read-only (PYTHONDONTWRITEBYTECODE)."""
import sys, os, csv, gzip, glob, pickle
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; R = '/home/user/FableDecomp'
src, dst = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
sys.path.insert(0, R + '/tools/decomp_pipeline'); os.chdir(R)
import naming_status as NS
ps = NS.pdb_sets()
ix = pickle.load(open(S + '/auto1/work/idx_r40b.pkl', 'rb')); rec = ix[1]
trk = {r['address'].lower().replace('0x', '').zfill(8): r for r in csv.DictReader(open(S + '/census/out/trk/real/NAMES.tsv'), delimiter='\t')}
mp = {}
for f in sorted(glob.glob(S + '/codex_review/symbol_map/out_d1bddab846/map_part*.tsv.gz')):
    for r in csv.DictReader(gzip.open(f, 'rt', errors='replace'), delimiter='\t'):
        mp[r['address'].lower()] = (r['tier'], r['name'])
def inp(s): return bool(s) and (s in ps or NS.norm(s) in ps)
import json, collections
BASE = json.load(open(S + '/auto1/work/base_r40.json'))
selfof = collections.defaultdict(set); maphome = collections.defaultdict(set)
for t_, r_ in BASE.items():
    if r_.get('self_leaf'): selfof[r_['self_leaf']].add(t_)
for a_, (ti_, n_) in mp.items():
    if n_ and ti_ in ('P1', 'P2', 'P3', 'P1a', 'P2a'): maphome[n_].add(a_)
def elsewhere(a, s):
    """'home' when the PDB spelling s has a proven home at another address (map P1-P3 there, or an agree_pdb self there): the label at a
    is propagated (PB1_TOKRESP_2, main's ruling b8b2bf130d); 'twin' when another open row carries the same self and nothing places it"""
    oth = selfof.get(s, set()) - {a}
    if (maphome.get(s, set()) - {a}) or any(BASE[x]['status'] == 'agree_pdb' for x in oth): return 'home'
    return 'twin' if oth else ''
w = open(dst, 'w'); w.write('address\ttier\tstatus_r40\tself_pdb\tX_pdb\tmap_tier\tmap_is_X\tverdict\n'); import collections; c = collections.Counter()
for r in csv.DictReader(open(src), delimiter='\t'):
    a = r['address']; X = r['X']; sf = rec.get(a, {}).get('self', ''); st = trk.get(a, {}).get('status', '-')
    sp, xp = inp(sf), inp(X); mt, mn = mp.get(a, ('-', ''))
    proven_map = mt in ('P1', 'P2', 'P3', 'P1a', 'P2a') and mn
    pdbsp = (BASE.get(a) or {}).get('pdb_spelling') or (sf if sp else '')   # the tracker's one PDB spelling at this address (the self or any caller's)
    if xp and sp and X != sf: v = 'both_pdb'
    elif xp: v = 'ok_pdb'
    elif proven_map and mn != X: v = 'BAD_map'
    elif pdbsp and pdbsp != X:
        e = elsewhere(a, pdbsp)
        v = 'ok_label_elsewhere' if e == 'home' else ('BAD_twin_self_pdb' if e == 'twin' else ('BAD_self_pdb' if pdbsp == sf else 'BAD_third_pdb'))
    else: v = 'ok_same'
    c[(r['tier'], v)] += 1
    w.write('\t'.join([a, r['tier'], st, 'y' if sp else 'n', 'y' if xp else 'n', mt, 'y' if (mn and mn == X) else ('n' if mn else '-'), v]) + '\n')
for k, n in sorted(c.items()): print(k, n)
