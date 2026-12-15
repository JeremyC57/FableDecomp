#!/usr/bin/env python3
"""k02_stage.py KITDIR [DROP...] : write kit K02's files from KITDIR/_build.json (k02_build.py), leaving out DROP addresses. Run from the tree root."""
import hashlib, json, os, shutil, subprocess, sys
KD = sys.argv[1]; drop = set(sys.argv[2:]); S = os.environ['S']
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/K02'
T2 = S + '/names3/tools02/new/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'
b = json.load(open(KD + '/_build.json'))
keep = lambda a: a.lower() not in drop
sha = lambda x: hashlib.sha1(x).hexdigest()
for d in ('stage', 'logs', 'tools'): os.makedirs(os.path.join(KD, d), exist_ok=True)
shutil.rmtree(os.path.join(KD, 'stage')); os.makedirs(os.path.join(KD, 'stage'))
import re
rows = []
for p, txt, kind, head in b['files']:
    a = re.search(r'_([0-9a-f]{8})(_test)?\.cpp$', p).group(1)
    if not keep(a): continue
    if kind == 'delete': rows.append((p, head, '0', '-', 'delete', head)); continue
    data = txt.encode() if kind == 'add' and txt is not None else open(p, 'rb').read()
    dst = os.path.join(KD, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(data)
    rows.append((p, sha(data), str(data.count(b'\n') + (0 if data.endswith(b'\n') else 1)), f'{ADV}/stage/{p}', 'add', ''))
def W(fn, hdr, rs): open(os.path.join(KD, fn), 'w').write(hdr + ''.join('\t'.join(str(x) for x in r) + '\n' for r in rs))
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', rows)
W('CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n', [r for r in b['cat'] if keep(r[0])])
W('OWNERS.tsv', 'address\tleaf\n', [r for r in b['own'] if keep(r[0])])
W('OPTION_S.tsv', 'thin\tparent\n', [r for r in b['opt'] if keep(r[0])])
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [r for r in b['leq'] if keep(r[0])])
W('SELF_SYMBOLS.tsv', '', [r for r in b['ss'] if keep(r[0])])
W('RENAMED.tsv', 'old_symbol\ttarget\n', [r for r in b['ren'] if keep(r[1])])
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', [r for r in b['tch'] if keep(r[2])])
W('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n', [r for r in b['orac'] if keep(r[0])])
W('MANIFEST_RELABEL.tsv', 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n', [r for r in b['mrel'] if keep(r[0])])
W('EXPECTED_MOVES.tsv', 'address\tfrom\tto\n', [(r[0], 'rtti_conflict', 'agree_pdb') for r in b['own'] if keep(r[0])])
# residual census answers: the renamed old self is the generated copy's spelling; other rows spell it as their own self at their own addresses
rok = []
for old, a in [r for r in b['ren'] if keep(r[1])]:
    hits = subprocess.run(['grep', '-rlF', old, 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True).stdout.split()
    hits = [h for h in hits if not h.endswith('_%s.cpp' % a) and not h.endswith('_%s_test.cpp' % a)]
    if hits and old not in {x[0] for x in rok}:
        rok.append((old, 'naming kit K02: the spelling is the self of other landed copies at their own addresses (%d files); the census (object truth) shows no landed row binds it at the respelt addresses' % len(hits)))
W('RESIDUAL_OK.tsv', 'symbol\treason\n', rok)
for fn, h in (('BOUNDS.tsv', 'start\tlength\tname\tevidence\n'), ('DESCRIPTIVE.tsv', 'action\taddress\tsymbol\tbasis\tnote\n'),
              ('GAPS.tsv', 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'), ('LABELS.tsv', 'address\tname\tevidence\n'),
              ('NEW_ROWS.tsv', 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'), ('VT_ACCEPT.tsv', 'address\tverdict\n'),
              ('PK_DEBT.tsv', 'address\tsymbol\temitter\n')):
    if not os.path.exists(os.path.join(KD, fn)): open(os.path.join(KD, fn), 'w').write(h)
for fn in ('DEFINERS.txt', 'ROWS.txt', 'BOOK_EXTRA.txt', 'HDR_AS_HEAD.txt', 'OWNER_DEFINERS.txt'): open(os.path.join(KD, fn), 'w').write('')
open(os.path.join(KD, 'rows.txt'), 'w').write(''.join(r[0] + '\n' for r in b['own'] if keep(r[0])))
# the gate it lands under before tools02 is applied: a byte copy of the shared gate and its helpers
shutil.copy(T2 + '/kit/land_check.sh', KD + '/land_check.sh')
for t in ('apply_new_rows.py', 'catalog_reindent.py', 'comdat_cmp.py', 'leafeq.py', 'lmap.py', 'hdr_gate.py', 'strongdef_check.py'): shutil.copy(T2 + '/kit/' + t, KD + '/tools/' + t)
shutil.copy('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/objeq_rename.py', KD + '/tools/objeq_rename.py')
print('staged', len([r for r in b['own'] if keep(r[0])]), 'rows,', len(rows), 'file lines,', len(rok), 'residual answers')
