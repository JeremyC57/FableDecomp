#!/usr/bin/env python3
"""e1_stage.py KITDIR KIT SCREEN.json [DROP...] : write the E1 kit's files from KITDIR/_build.json (e1_build.py), leaving out DROP addresses.
Run from the worktree root. Also writes MAP_NO_HOME.tsv (the screened clean rows whose LEAFEQ map pair has no table home at the old target)."""
import hashlib, json, os, re, shutil, subprocess, sys
KD, KIT, SCR = sys.argv[1:4]; drop = set(sys.argv[4:])
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/' + KIT
b = json.load(open(KD + '/_build.json'))
keep = lambda a: a.lower() not in drop
sha = lambda x: hashlib.sha1(x).hexdigest()
for d in ('stage', 'logs'): os.makedirs(os.path.join(KD, d), exist_ok=True)
shutil.rmtree(os.path.join(KD, 'stage')); os.makedirs(os.path.join(KD, 'stage'))
for f in os.listdir(KD + '/logs'):
    if f.startswith('vt_') and f.endswith('.expected'): os.remove(KD + '/logs/' + f)
rows = []
for p, txt, kind, head in b['files']:
    a = re.search(r'_([0-9a-f]{8})(_test)?\.cpp$', p).group(1)
    if not keep(a): continue
    if kind == 'delete': rows.append((p, head, '0', '-', 'delete', head)); continue
    data = txt.encode() if txt is not None else open(p, 'rb').read()
    dst = os.path.join(KD, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(data)
    rows.append((p, sha(data), str(data.count(b'\n') + (0 if data.endswith(b'\n') else 1)), f'{ADV}/stage/{p}', kind if kind == 'replace' else 'add', head if kind == 'replace' else ''))   # (names13) in-place replace
def W(fn, hdr, rs): open(os.path.join(KD, fn), 'w').write(hdr + ''.join('\t'.join(str(x) for x in r) + '\n' for r in rs))
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', rows)
W('CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n', [r for r in b['cat'] if keep(r[0])])
W('OWNERS.tsv', 'address\tleaf\n', [r for r in b['own'] if keep(r[0])])
W('OPTION_S.tsv', 'thin\tparent\n', [r for r in b['opt'] if keep(r[0])])
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [r for r in b['leq'] if keep(r[0])])
W('SELF_SYMBOLS.tsv', '', [r for r in b['ss'] if keep(r[0])])
W('RENAMED.tsv', 'old_symbol\ttarget\n', [r for r in b['ren'] if keep(r[1])])
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', [r for r in b['tch'] if keep(r[3] if r[0] == 'delete' else (r[2] if r[0] == 'add' else r[3]))])
W('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n', [r for r in b['orac'] if keep(r[0])])
W('MANIFEST_RELABEL.tsv', 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n', [r for r in b['mrel'] if keep(r[0])])
W('EXPECTED_MOVES.tsv', 'address\tfrom\tto\n', [(r[0], 'rtti_identified', 'agree_pdb') for r in b['own'] if keep(r[0])])
W('VT_ACCEPT.tsv', 'address\tverdict\n', [r for r in b['vta'] if keep(r[0])])
for a, t in b['vt_exp'].items():
    if keep(a): open(f'{KD}/logs/vt_{a}.expected', 'w').write(t)
rok = []
for old, a in [r for r in b['ren'] if keep(r[1])]:
    hits = subprocess.run(['grep', '-rlF', old, 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True).stdout.split()
    hits = [h for h in hits if not h.endswith('_%s.cpp' % a) and not h.endswith('_%s_test.cpp' % a)]
    if hits and old not in {x[0] for x in rok}:
        rok.append((old, '%s: the spelling is text in %d other landed file(s) (%s); the census (object truth) shows no landed row binds it at 0x%s' % (KIT, len(hits), ' '.join(h.split('/')[-1] for h in hits[:3]), a.upper())))
W('RESIDUAL_OK.tsv', 'symbol\treason\n', rok)
for fn, h in (('BOUNDS.tsv', 'start\tlength\tname\tevidence\n'), ('DESCRIPTIVE.tsv', 'action\taddress\tsymbol\tbasis\tnote\n'),
              ('GAPS.tsv', 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'), ('LABELS.tsv', 'address\tname\tevidence\n'),
              ('NEW_ROWS.tsv', 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'),
              ('PK_DEBT.tsv', 'address\tsymbol\temitter\n')):
    open(os.path.join(KD, fn), 'w').write(h)
for fn in ('DEFINERS.txt', 'ROWS.txt', 'BOOK_EXTRA.txt', 'HDR_AS_HEAD.txt', 'OWNER_DEFINERS.txt', 'RENAME.tsv', 'NOHOME_BOOK.tsv'): open(os.path.join(KD, fn), 'w').write('')
open(os.path.join(KD, 'rows.txt'), 'w').write(''.join(r[0] + '\n' for r in b['own'] if keep(r[0])))
shutil.copy('rebuild/candidates/manual/pending/2026-12-15_plan3/K02/land_check.sh', KD + '/land_check.sh')
# the screened clean rows held out: a LEAFEQ map pair whose new callee name has no table home at the old callee's target
R = json.load(open(SCR)); mn = [r for r in R if not r['why'] and not r['map_ok']]
W('MAP_NO_HOME.tsv', 'e1\tdeleting_dtor\tparent\thead_callee\thead_target\tparent_callee\n',
  [(r['e1'], r['dtor'], r['parent'], z['old'], z['t_old'], z['new']) for r in sorted(mn, key=lambda r: r['e1']) for z in r['maptgt'] if not z['ok']])
print('staged', len([r for r in b['own'] if keep(r[0])]), 'rows,', len(rows), 'file lines,', len(rok), 'residual answers,', len(mn), 'map-no-home rows')
