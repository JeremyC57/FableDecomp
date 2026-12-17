#!/usr/bin/env python3
"""decisions_check.py: check naming decisions BEFORE anyone edits a row (PLAN5 section 5).

A decision is one line of a DECISIONS.tsv: `address  new_symbol  basis  evidence  lane`
  address     retail address (8 hex digits) the name is for
  new_symbol  the full mangled spelling every landed row will bind there
  basis       `pdb` / `rtti` / `one-pdb:<set>` for a proven name, else a descriptive_names basis
              (`style:...`, `string:0x... "..."`, `sdk:...`, `fse:...`, `egocore:...`, `one-source:...`);
              `std` / `compiler` for a name the tracker classes as std / compiler-generated (STLport, `_$E`, `??_G`, a proven C name)
  evidence    free text (where the name was read)
  lane        A / B / C / CODEX / TRUTH
The tool reads only committed files plus the DECISIONS files given, so Codex can run it too.

Checks (the count each stopped in Codex pass 33 is in codex/RULES.md):
  LANE        the address is in that lane's plan5/assign/<lane>/ lists (an A / B / C / CODEX file wins over parked and truth, so a
              pilot list the coordinator puts into a lane's folder is that lane's)
  STANDIN     the new symbol carries a stand-in marker (the tracker's own STANDIN pattern)
  ONE_ADDRESS the new symbol is already bound at another address (reloc_bindings, self_symbols) or decided
              for another address in any DECISIONS file given; per-TU compiler names and SHARED_PDB names excepted, and a
              name bound at an address that has its own decision for a different name (a class move frees it)
  TWO_NAMES   two decisions give one address different symbols
  BASIS       a name in no PDB name set has no concrete basis, or a PDB name carries a descriptive basis
  COVERAGE    (with --rows KIT_ROWS.txt) a landed row that binds the address (assign `rows_touched`) is not in the kit
Exit status 1 when any line fails. Output: one `FAIL <check> <address> <detail>` line each, then a summary.

Usage (repo root): python3 decisions_check.py [--rows ROWS.txt] [--pending] DECISIONS.tsv [MORE_DECISIONS.tsv ...]
The first file is the one being checked; the others are the pending ledger (other lanes' decisions not yet landed).
--pending adds the ledger on FullDecomp: every DECISIONS.tsv of a kit folder under pending/2026-12-15_plan3/ or
pending/2026-12-17_codex_plan5/ (and plan5/decisions/*.tsv) whose kit has no landing batch (batches/*_landing_*_<KIT>) yet.
"""
import collections, csv, glob, os, re, sys
csv.field_size_limit(10 ** 9)
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *['..'] * 6))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
import naming_status as ns
PER_TU = re.compile(r'^(_\$E\d+|_\$S\d+|\?\$S\d+@|.*\?A0x[0-9a-f]{8}@)')
PER_TU_COMPILER = re.compile(r'^(_\$E\d+|_\$S\d+|\?\$S\d+@|__real@([0-9a-f]{8}|[0-9a-f]{16})$)')   # __real@: the literal's value (tracker checks the bytes)   # compiler-made per-TU names: basis `compiler` (P5C_EP_1)
BASIS = re.compile(r'^(style|string|sdk|fse|egocore|one-source|best-evidence|two-source):\S')
P5 = os.path.join(ROOT, 'rebuild', 'candidates', 'manual', 'naming', 'plan5')


def tsv(p):
    return list(csv.DictReader(open(p, encoding='utf-8', errors='replace'), delimiter='\t'))


def main():
    args = sys.argv[1:]
    rows = None; pending = False
    while args and args[0] in ('--rows', '--pending'):
        if args[0] == '--pending': pending = True; args = args[1:]; continue
        rows = {l.split()[0].lower().replace('0x', '') for l in open(args[1]) if l.strip()}; args = args[2:]
    if not args: sys.exit(__doc__)
    if pending:
        M = os.path.join(ROOT, 'rebuild', 'candidates', 'manual')
        landed = {os.path.basename(b).split('_landing_', 1)[1].split('_', 1)[-1] for b in glob.glob(os.path.join(M, 'batches', '*_landing_*'))}
        me = os.path.abspath(args[0])
        for f in sorted(glob.glob(os.path.join(M, 'pending', '2026-12-15_plan3', '*', 'DECISIONS.tsv')) +
                        glob.glob(os.path.join(M, 'pending', '2026-12-17_codex_plan5', '*', 'DECISIONS.tsv')) +
                        glob.glob(os.path.join(P5, 'decisions', '*.tsv'))):
            kit = os.path.basename(os.path.dirname(f)) if f.endswith('DECISIONS.tsv') else os.path.basename(f)[:-4]
            if os.path.abspath(f) != me and kit not in landed: args.append(f)
    pdb = ns.pdb_names()
    lane_of, touched = {}, {}
    for f in glob.glob(os.path.join(P5, 'assign', '*', '*.tsv')):
        ln = os.path.basename(os.path.dirname(f)).upper()
        for r in tsv(f):
            if ln in ('A', 'B', 'C', 'CODEX') or r['address'] not in lane_of: lane_of[r['address']] = ln
            touched[r['address']] = {x for x in r['rows_touched'].split(',') if x}
    bound = collections.defaultdict(set)
    for r in tsv(os.path.join(ROOT, 'rebuild', 'oracles', 'reloc_bindings.tsv')): bound[r['symbol']].add(r['target'].lower())
    for r in tsv(os.path.join(ROOT, 'rebuild', 'oracles', 'self_symbols.tsv')):
        if r['symbol']: bound[r['symbol']].add(r['address'].lower())
    shared = {r['symbol'] for r in tsv(os.path.join(ROOT, 'rebuild', 'candidates', 'manual', 'naming', 'status', 'SHARED_PDB.tsv'))}
    mine = tsv(args[0])
    ledger = [(f, r) for f in args if os.path.isfile(f) for r in tsv(f)]      # an unmatched glob is an empty ledger
    by_sym, by_addr = collections.defaultdict(set), collections.defaultdict(set)
    for f, r in ledger:
        a = r['address'].lower().replace('0x', '')
        by_sym[r['new_symbol']].add(a); by_addr[a].add(r['new_symbol'])
    fails = collections.Counter(); two = set()
    def fail(k, a, d): fails[k] += 1; print('FAIL\t%s\t%s\t%s' % (k, a, d))
    for r in mine:
        a, s, b, ln = r['address'].lower().replace('0x', ''), r['new_symbol'], r.get('basis', ''), r.get('lane', '').upper()
        if lane_of.get(a) != ln: fail('LANE', a, 'assigned to %s, decision from %s' % (lane_of.get(a, 'no lane'), ln or '?'))
        if ns.STANDIN.search(s): fail('STANDIN', a, s[:100])
        if not PER_TU.match(s) and s not in shared:
            far = by_sym[s] - {a}
            far |= {x for x in bound.get(s, set()) - {a} if not (by_addr.get(x) and s not in by_addr[x])}
            if far: fail('ONE_ADDRESS', a, '%s is also at %s' % (s[:80], ','.join(sorted(far)[:4])))
        if len(by_addr[a]) > 1 and a not in two: two.add(a); fail('TWO_NAMES', a, ' | '.join(x[:60] for x in sorted(by_addr[a])))
        proven = ns.norm(s) in pdb or s in pdb
        if not proven and (ns.is_std(s) or PER_TU_COMPILER.match(s)):
            if b not in ('std', 'compiler'): fail('BASIS', a, 'a std / compiler name takes basis std or compiler, not %r' % b[:40])
        elif proven and BASIS.match(b): fail('BASIS', a, 'a PDB name takes no descriptive basis (%s)' % b[:40])
        elif not proven and not (BASIS.match(b) or b.startswith('rtti')): fail('BASIS', a, 'no PDB set holds the name and the basis is %r' % b[:40])
        if rows is not None:
            miss = touched.get(a, set()) - rows
            if miss: fail('COVERAGE', a, '%d binding rows not in the kit: %s' % (len(miss), ','.join(sorted(miss)[:5])))
    print('checked %d decisions against %d ledger lines: %s' % (len(mine), len(ledger), dict(fails) or 'all pass'))
    sys.exit(1 if fails else 0)


if __name__ == '__main__':
    main()
