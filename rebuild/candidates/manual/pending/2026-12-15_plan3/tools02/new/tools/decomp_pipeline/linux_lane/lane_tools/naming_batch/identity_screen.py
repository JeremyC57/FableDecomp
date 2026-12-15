#!/usr/bin/env python3
"""identity_screen.py (tools02 G6, PLAN3 section 6): the callee-identity batch screen. A screen only: it writes a verdict per line and edits
nothing.

usage (repo root of the tree to screen, lane env: S set):
  identity_screen.py IN.tsv OUT.tsv [--rec REC.json] [--cache DIR]
IN.tsv is either
  - a PLAN3 kit / I-list file (columns address ... target_spelling owner_rows ...; `#` lines skipped): every owner row's object-truth
    pair (symbol X, address) whose X is not the target spelling becomes one line, or
  - a plain list with columns binder, symbol, target.
REC.json is a naming_status --dump-rec of the same tree (made here when absent; 7 s).

The census target IS the retail call target (the census reads it from retail's relocation at the same offset), so the question is which
address OWNS the name X the binder spells there. Per line it reports:
  X_self_at      landed rows whose own object defines X (self_symbols / census self), other than the target
  X_bound_at     other targets that some landed row binds with X (object truth)
  X_sets / P_sets  the PDB name sets holding X and the target's spelling P (egor, fablewin, egod)
  P              the target's PDB spelling (tracker), else its landed self
  P_bound_at     other targets bound with P (a PDB name at two addresses is an identity question: retail has no ICF, GOTCHAS 458)
  refs_T / refs_home  rel32 calls (+ absolute dwords) to the target / to X's other home in the binder's retail bytes
  pdb_order      for a pair of homes (A' = X's home, T): whether the PDB build order of X and P agrees with the retail order of A' and T
                 in each PDB that holds both (egor / fablewin addresses), `agree`, `disagree`, or `-`
verdict:
  respell            X is not the target's name and nothing argues against moving the binder to P (X's home, if any, is not referenced
                     by the binder in retail, P names one address, the binder references the target in retail)
  respell_xhome      as respell, and X is the landed self of another address A' (the binder's text names A''s function: a wrong-callee
                     name hidden by relocation masking); PDB order agrees or is unknown
  identity_ruling    P is bound at 2+ addresses, X and P are in the same PDB set at addresses whose order contradicts retail, or the target
                     itself defines X as its self while another row does too (duplicate self): two sources before any edit
  respell_swap       the binder spells X at the target and the target's name P at X's home A' (both reached in retail): two names crossed
                     in one binder; respell both with one swap map (t04's mouse buttons)
  both_referenced    the binder's retail bytes reach the target AND X's other home: decide per call site by hand
  not_referenced     the binder's retail bytes do not reach the target (no rel32 / dword): the pair or the catalog bytes need a look
  unbound            the pair is not in the census at this tree (stale list, or the binder's source has no cache entry)"""
import argparse, collections, json, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import census_pairs as CP

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('inp'); ap.add_argument('out')
    ap.add_argument('--rec', default=''); ap.add_argument('--cache', default=os.path.join(os.environ.get('S', ''), 'census', 'cache'))
    a = ap.parse_args(); root = os.getcwd()
    if not a.rec:
        a.rec = os.path.join(os.path.dirname(os.path.abspath(a.out)), '_identity_rec.json')
        subprocess.run(['python3', 'tools/decomp_pipeline/naming_status.py', '--out', a.rec + '.d', '--dump-rec', a.rec], check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    rec = json.load(open(a.rec))
    ent = CP.catalog(root); P_, miss = CP.pairs(root, a.cache, ent=ent); B = CP.binders(P_); code = CP.retail_bytes(root)
    selfat = collections.defaultdict(set); tgts = collections.defaultdict(set)
    for (s, t), bs in B.items(): tgts[s].add(t)
    for x in list(P_):
        if x.endswith('#self') and P_[x]: selfat[P_[x]].add(x[:8])
    for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[1]: selfat[q[1]].add(q[0].lower())
    sets = collections.defaultdict(set); order = collections.defaultdict(dict)
    for fn, lab in (('egor_pdb_names.tsv', 'egor'), ('fablewin_pdb_names.tsv', 'fablewin')):
        for l in open('ghidra_out/' + fn, encoding='utf-8', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1: sets[q[1]].add(lab); order[lab].setdefault(q[1], int(q[0], 16) if all(c in '0123456789abcdefABCDEF' for c in q[0]) else None)
    for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 2 and q[2] == '1' and not q[0].startswith('#') and '@std@@' not in q[0]: sets[q[0]].add('egod')
    # the input lines
    lines = []; raw = [l.rstrip('\n').split('\t') for l in open(a.inp, encoding='utf-8') if l.strip() and not l.startswith('#')]
    h = raw[0]
    if 'binder' in h and 'symbol' in h and 'target' in h:
        ib, isy, it = h.index('binder'), h.index('symbol'), h.index('target')
        for r in raw[1:]: lines.append((r[ib].lower(), r[isy], r[it].lower(), ''))
    else:
        ia, ip, io = h.index('address'), h.index('target_spelling') if 'target_spelling' in h else h.index('target_or_best'), h.index('owner_rows')
        for r in raw[1:]:
            t = r[ia].lower(); P = r[ip] if len(r) > ip else ''
            for o in (r[io].split(',') if len(r) > io else []):
                o = o.strip().lower()
                if not o: continue
                xs = sorted({s for s, tt in P_.get(o, []) if tt == t and s != P})
                if o == t and P_.get(o + '#self') and P_[o + '#self'] != P: xs = sorted(set(xs) | {P_[o + '#self']})
                for x in xs or ['-']: lines.append((o, x, t, P))
    out = open(a.out, 'w'); C = collections.Counter()
    out.write('binder\tsymbol\ttarget\tP\tverdict\tX_self_at\tX_bound_at\tX_sets\tP_sets\tP_bound_at\trefs_T\trefs_home\tpdb_order\tnote\n')
    for b, X, t, P in lines:
        r = rec.get(t, {}); P = P or r.get('pdb_spelling') or r.get('self_leaf') or ''
        is_self = b == t and X != '-' and P_.get(b + '#self') == X   # the target's own definition (an X_self line), not a relocation pair
        bound = is_self or (X != '-' and (X, t) in B and b in B[(X, t)])
        if X == '-' or b in miss or not bound:
            v = 'unbound'; note = 'no cache entry for the binder source' if b in miss else 'pair not in the census at this tree'
            out.write('\t'.join([b, X, t, P, v, '', '', '', '', '', '', '', '', note]) + '\n'); C[v] += 1; continue
        xself = sorted(selfat.get(X, set()) - {t}); xbound = sorted(tgts.get(X, set()) - {t}); pbound = sorted(tgts.get(P, set()) - {t}) if P else []
        homes = sorted(set(xself) | set(xbound))
        bc = code.get(b, b'')
        rt = CP.retail_refs(b, bc, t) if bc else None
        rh = {hm: CP.retail_refs(b, bc, hm) for hm in homes} if bc else {}
        refs_home = ','.join('%s:%d+%d' % (hm, c[0], c[1]) for hm, c in rh.items() if sum(c)) or '-'
        po = []
        hm1 = xself[0] if xself else (xbound[0] if xbound else None)
        if hm1 and P:
            for lab in ('egor', 'fablewin'):
                ox, op = order[lab].get(X), order[lab].get(P)
                if ox is not None and op is not None and ox != op:
                    po.append('%s:%s' % (lab, 'agree' if (ox < op) == (int(hm1, 16) < int(t, 16)) else 'disagree'))
        pdb_order = ','.join(po) or '-'
        dup_self = t in selfat.get(X, set()) and xself
        if is_self:
            rt = (0, 0); refs_home = '-'
            if xself: v, note = 'identity_ruling', 'self line: X is also the landed self of ' + ','.join(xself) + ' (duplicate self)'
            elif 'disagree' in pdb_order: v, note = 'identity_ruling', 'self line: PDB order of X and P contradicts the retail order'
            elif len(pbound) >= 1 and P in sets: v, note = 'identity_ruling', 'self line: P is bound at another address too'
            elif xbound: v, note = 'respell_xhome', 'self line: callers bind X at ' + ','.join(xbound[:4])
            else: v, note = 'respell', 'self line'
        elif rt is None: v, note = 'not_referenced', 'no retail bytes for the binder in auto-re-candidates.tsv'
        elif sum(rt) == 0: v, note = 'not_referenced', 'binder retail bytes do not reach the target'
        elif any(sum(c) for c in rh.values()) and xself and P and any((P, hm) in P_.get(b, []) for hm in xself) and 'disagree' not in pdb_order:
            v, note = 'respell_swap', 'the binder spells X at the target and P at X\'s home %s: one swap map, both lines' % ','.join(hm for hm in xself if (P, hm) in P_.get(b, []))
        elif any(sum(c) for c in rh.values()): v, note = 'both_referenced', 'binder retail bytes reach the target and X\'s other home'
        elif dup_self: v, note = 'identity_ruling', 'the target and another row both define X as their self (duplicate self)'
        elif len(pbound) >= 1 and P in sets: v, note = 'identity_ruling', 'P is bound at another address too'
        elif 'disagree' in pdb_order: v, note = 'identity_ruling', 'PDB order of X and P contradicts the retail order of their homes'
        elif xself: v, note = 'respell_xhome', 'X is the landed self of ' + ','.join(xself)
        else: v, note = 'respell', ''
        C[v] += 1
        out.write('\t'.join([b, X, t, P, v, ','.join(xself) or '-', ','.join(xbound[:8]) or '-', ','.join(sorted(sets.get(X, ()))) or '-',
                             ','.join(sorted(sets.get(P, ()))) or '-', ','.join(pbound[:8]) or '-', '%d+%d' % rt, refs_home, pdb_order, note]) + '\n')
    out.close()
    print('identity screen: %d lines; %s' % (sum(C.values()), ', '.join('%s %d' % kv for kv in sorted(C.items()))))

if __name__ == '__main__':
    main()
