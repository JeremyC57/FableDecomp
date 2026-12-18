#!/usr/bin/env python3
"""pl_redit.py R.tsv LINES.tsv [--report OUT.tsv] : the route R edits (plain token respells of a self), applied in the worktree (cwd).
For each KIT line of side X_self: X = the row's self spelling at HEAD (respell_batch prep's LINES.tsv, self == y), P = the decision.
The code after the qualified name must be the same in X and P (shape `token`); the name parts that differ are renamed as whole
identifiers, in code only, in the row's own source and its test (plan5/tools/apply_tokens.py --allow-short --allow-existing --files:
never outside the row's files), and the `// Leaf:` line is set to P. respell_batch build then proves the row (objeq_rename, header
policy, second-target and orphan checks) or reverts it. Binder lines (side P_self) get no edit here: they need a declaration port.
One line per row on stdout / in the report: address, status (EDITED | SKIP reason), token pairs."""
import sys, os, re, csv, glob, subprocess
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
kit = [l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if l.strip() and not l.startswith('address\t')]
L = list(csv.DictReader(open(sys.argv[2]), delimiter='\t', quoting=csv.QUOTE_NONE)); ent = CP.catalog(os.getcwd()); rep = []
def parts(s):
    """(prefix, [name parts], tail) of a decorated name: ??_GA@B@@UAEPAXI@Z -> ('??_G', ['A','B'], 'UAEPAXI@Z'); None for templates"""
    m = re.match(r'^(\?\?_[A-Z]|\?\?[0-9A-Z]|\?)([A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)@@(.*)$', s)
    return (m.group(1), m.group(2).split('@'), m.group(3)) if m and '?$' not in m.group(2) else None
for k in kit:
    a, side, P = k[0].lower(), k[3], k[5]
    if side != 'X_self': continue
    xs = [l['X'] for l in L if l['owner'] == a and l['target'] == a and l['self'] == 'y']
    def out(st, pairs=''): rep.append((a, st, pairs)); print(a, st, pairs, sep='\t')
    if len(xs) != 1: out('SKIP no_single_self_spelling_at_head'); continue
    px, pp = parts(xs[0]), parts(P)
    if not px or not pp: out('SKIP template_or_unparsed_name'); continue
    if px[0] != pp[0] or px[2] != pp[2] or len(px[1]) != len(pp[1]): out('SKIP not_a_token_respell (prefix, scope depth or signature differs)'); continue
    pairs = sorted({(o, n) for o, n in zip(px[1], pp[1]) if o != n})
    if not pairs: out('SKIP same_name'); continue
    if len({o for o, _ in pairs}) != len(pairs): out('SKIP one_token_two_names'); continue
    src = 'rebuild/src/compiled/' + ent[a]['Source'].replace('\\', '/')
    files = [src] + [f for f in glob.glob('rebuild/tests/**/*_%s_test.cpp' % a, recursive=True)]
    head = open(src, errors='replace').read()
    if re.search(r'(?m)^\s*#include\s+"\.\./src/compiled', head): out('SKIP row_includes_another_row (alias / thin row)'); continue
    TD = os.environ.get('FABLE_P5_WORK', 'work/pipeline5') + '/tmp_pl_redit'; os.makedirs(TD, exist_ok=True); mp = TD + '/%s.map' % a; fl = TD + '/%s.files' % a
    open(mp, 'w').write('old_token\tnew_token\n' + ''.join('%s\t%s\n' % p for p in pairs)); open(fl, 'w').write('\n'.join(files) + '\n')
    q = subprocess.run([sys.executable, 'rebuild/candidates/manual/naming/plan5/tools/apply_tokens.py', '--allow-short', '--allow-existing', '--files', fl, mp], capture_output=True, text=True)
    if q.returncode or 'REFUSE' in q.stdout: out('SKIP apply_tokens: ' + ' | '.join(l for l in (q.stdout + q.stderr).splitlines() if 'REFUSE' in l or 'rror' in l)[:160]); continue
    t = open(src, newline='', errors='replace').read(); n = re.sub(r'(?m)^(//\s*Leaf:\s*)\S+', lambda m: m.group(1) + P, t, count=1)
    if n != t: open(src, 'w', newline='').write(n)
    out('EDITED', ' '.join('%s->%s' % p for p in pairs))
if '--report' in sys.argv:
    open(sys.argv[sys.argv.index('--report') + 1], 'w').write('address\tstatus\tpairs\n' + ''.join('\t'.join(r) + '\n' for r in rep))
