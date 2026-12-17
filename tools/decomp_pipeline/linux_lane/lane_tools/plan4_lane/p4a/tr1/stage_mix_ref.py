#!/usr/bin/env python3
# stage.py WT KD KIT CFGDIR : write a C7 kit into KD from c7a/new (WT = a clean worktree for the HEAD sha1s).
# CFGDIR holds rows.tsv (addr relpath old_leaf new_leaf), extra.tsv (repo_path new_file_basename), tables.tsv (TABLE_CHANGES lines),
# t3.tsv (T3_ADD lines), desc.tsv (DESCRIPTIVE lines), hdr_as_head.txt, optional.
import hashlib, os, shutil, sys
WT, KD, KIT, CFG = sys.argv[1:5]; M = os.path.dirname(os.path.abspath(__file__)); NEW = M + '/new'
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/' + KIT
sha = lambda b: hashlib.sha1(b).hexdigest()
def hsha(p):
    q = os.path.join(WT, p)
    return sha(open(q, 'rb').read()) if os.path.exists(q) else ''
def rd(fn):
    p = os.path.join(CFG, fn)
    if not os.path.exists(p): return []
    return [l.rstrip('\n').split('\t') for l in open(p) if l.strip() and not l.startswith('#')]
ROWS = rd('rows.tsv')
RA = {l.split('\t')[0]: l.split('\t')[1] for l in open(WT + '/rebuild/oracles/reloc_audit.tsv') if '\t' in l}
GR = {l.split('\t')[0]: l.split('\t')[2] for l in open(WT + '/rebuild/oracles/self_symbols.tsv') if l.count('\t') >= 3}
files = [('rebuild/src/compiled/' + r[1], NEW + '/' + os.path.basename(r[1])) for r in ROWS if os.path.exists(NEW + '/' + os.path.basename(r[1]))]
files += [(e[0], NEW + '/' + e[1]) for e in rd('extra.tsv')]
if os.path.isdir(KD + '/stage'): shutil.rmtree(KD + '/stage')
os.makedirs(KD + '/logs', exist_ok=True)
rows = []
for p, src in files:
    data = open(src, 'rb').read(); dst = os.path.join(KD, 'stage', p); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(data)
    h = hsha(p)
    rows.append((p, sha(data), str(data.count(b'\n') + (0 if data.endswith(b'\n') else 1)), ADV + '/stage/' + p, 'replace' if h else 'add', h))
def W(fn, hdr, rs): open(os.path.join(KD, fn), 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rs))
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', rows)
W('OWNERS.tsv', 'address\tleaf\n', [(r[0], r[3]) for r in ROWS])
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', [(r[0], r[2], r[3], r[4] if len(r) > 4 else '', r[5] if len(r) > 5 else '') for r in ROWS])
W('SELF_SYMBOLS.tsv', '', [(r[0], r[3], GR.get(r[0], RA.get(r[0], 'MATCH')), r[3]) for r in ROWS if r[2] != r[3]])
W('OPTION_S.tsv', 'thin\tparent\n', rd('option_s.tsv'))
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', rd('tables.tsv'))
W('T3_ADD.tsv', 'source\taddress\tunit\treason\n', rd('t3.tsv'))
W('RESIDUAL_OK.tsv', 'symbol\treason\n', rd('residual_ok.tsv'))
W('DESCRIPTIVE.tsv', 'action\taddress\tsymbol\tbasis\tnote\n', rd('desc.tsv'))
open(KD + '/rows.txt', 'w').write(''.join(r[0] + '\n' for r in ROWS))
hah = os.path.join(CFG, 'hdr_as_head.txt')
open(KD + '/HDR_AS_HEAD.txt', 'w').write(open(hah).read() if os.path.exists(hah) else '')
for fn, h in (('BOUNDS.tsv', 'start\tlength\tname\tevidence\n'),
              ('GAPS.tsv', 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n'), ('LABELS.tsv', 'address\tname\tevidence\n'),
              ('NEW_ROWS.tsv', 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'),
              ('PK_DEBT.tsv', 'address\tsymbol\temitter\n'), ('CATALOG_EDITS.tsv', 'address\tfield\told\tnew\n'), ('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n'),
              ):
    open(os.path.join(KD, fn), 'w').write(h)
for fn in ('DEFINERS.txt', 'ROWS.txt', 'BOOK_EXTRA.txt', 'OWNER_DEFINERS.txt', 'RENAME.tsv', 'NOHOME_BOOK.tsv', 'CATALOG_REINDENT.txt'):
    open(os.path.join(KD, fn), 'w').write('')
W('MANIFEST_RELABEL.tsv', 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n', rd('relabel.tsv'))
W('RENAMED.tsv', 'old_symbol\ttarget\n', rd('renamed.tsv'))
shutil.copy(CFG + '/DECISIONS.tsv', KD + '/DECISIONS.tsv')
if os.path.exists(CFG + '/EXPECTED_MOVES.tsv'): shutil.copy(CFG + '/EXPECTED_MOVES.tsv', KD + '/EXPECTED_MOVES.tsv')
elif not os.path.exists(KD + '/EXPECTED_MOVES.tsv'): open(KD + '/EXPECTED_MOVES.tsv', 'w').write('address\tfrom\tto\n')
shutil.copy(WT + '/rebuild/candidates/manual/pending/2026-12-15_plan3/P4A_R11B2/land_check.sh', KD + '/land_check.sh')
print('staged', len(rows), 'files,', len(ROWS), 'owners')
W('VT_ACCEPT.tsv', 'address\tverdict\n', rd('vt_accept.tsv'))
import glob
for e in glob.glob(CFG + '/logs/*.expected'): shutil.copy(e, KD + '/logs/')
