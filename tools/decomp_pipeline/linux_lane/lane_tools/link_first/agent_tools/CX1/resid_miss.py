#!/usr/bin/env python3
"""resid_miss.py KITDIR... : the landed rows respell_batch's residual check (residual_ok) would grep for each kit address's current self
(and HAND old spellings), whose census cache entry is missing at their current text. Prints the addresses (feed to census/drv.py)."""
import re, subprocess, hashlib, os, sys
R = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_cx1'; os.chdir(R); C = os.environ['FABLE_CENSUS_CACHE']
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); src2a = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv and 'Source' in kv: src2a['rebuild/src/compiled/' + kv['Source']] = kv['Address'].lower()
self = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and q[1]: self.setdefault(q[0], q[1])
xs = set()
for k in sys.argv[1:]:
    for l in open(k + '/KIT.tsv').read().splitlines()[1:]:
        a = l.split('\t')[0]
        if a in self: xs.add(self[a])
    if os.path.exists(k + '/HAND.in'):
        for l in open(k + '/HAND.in').read().splitlines():
            q = l.split('\t')
            if len(q) > 2: xs.add(q[1])
miss = set()
for x in xs:
    dm = subprocess.run(['llvm-undname', x], capture_output=True, text=True).stdout.strip().splitlines()
    m = (re.search(r'(\w+)::(~?\w+)\(', dm[-1]) or re.search(r'(\w+)::(\w+)$', dm[-1])) if dm else None
    pat = r'\b%s::%s\b' % (m.group(1), m.group(2)) if m else re.escape(x)
    for h in subprocess.run(['grep', '-rlE', pat, 'rebuild/src/compiled'], capture_output=True, text=True).stdout.split():
        a = src2a.get(h)
        if not a: continue
        sh = hashlib.sha1(open(h, 'rb').read()).hexdigest()
        if not os.path.exists('%s/%s.%s.tsv' % (C, a, sh)): miss.add(a)
print('\n'.join(sorted(miss)))
