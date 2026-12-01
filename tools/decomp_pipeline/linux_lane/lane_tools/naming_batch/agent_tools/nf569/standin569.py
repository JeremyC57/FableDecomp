#!/usr/bin/env python3
"""standin569.py <xr.tsv> [after.json]: every callee pair (target, spelling) of a row's object (nf.py xr) whose spelling is not the
target's tracker self, with the target's status and self: a pair whose target has a PDB-named self (agree_pdb / split_fixable) is a
stand-in with a real name to move to (NF561-3 / R499-2), unless the pair is the row's own leaf."""
import json, sys
a = json.load(open(sys.argv[2] if len(sys.argv) > 2 else
    '/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lhp37b/post_trk/trk/after.json'))
for l in open(sys.argv[1]):
    q = l.rstrip('\n').split('\t')
    if len(q) < 2 or len(q[0]) != 8: continue
    t, s = q[0], q[1]; r = a.get(t) or {}
    sp = str(r.get('spellings') or ''); parts = [p.strip() for p in sp.split('||')]
    selfs = [p.rsplit(' (', 1)[0] for p in parts if p.endswith(',self)') or p.endswith('(self)')]
    if s in selfs: continue
    flag = 'REALNAME' if r.get('status') in ('agree_pdb', 'split_fixable', 'split_pdb_multi') else 'debt?'
    print('\t'.join([flag, t, str(r.get('status')), s[:110], (selfs[0] if selfs else '-')[:110]]))
