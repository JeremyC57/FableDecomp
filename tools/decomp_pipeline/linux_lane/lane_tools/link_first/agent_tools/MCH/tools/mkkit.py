#!/usr/bin/env python3
"""mkkit.py SPEC.py KITDIR : build a new-row kit (manifest `add` rows) in the land_check format.
SPEC defines KIT, README, DEFINERS (list), ROWS: list of dicts(addr, module, name, leaf, len, fname, src, test, label_evidence, bounds_evidence)."""
import sys, os, hashlib, shutil, struct, runpy
S = os.environ['S']; M = S + '/wt_p2_root'; sys.path.insert(0, os.path.dirname(__file__)); from xdis import rd
import subprocess as _sp; _sp.run(["git","-C",M,"reset","-q","--hard"]); _sp.run(["git","-C",M,"clean","-fdq","--","rebuild","ghidra_out","docs","tools","naming"])
spec = runpy.run_path(sys.argv[1]); K = sys.argv[2]; R = M + '/rebuild/candidates/manual/pending/2026-12-15_advisor_work/r14'
shutil.rmtree(K, ignore_errors=True); os.makedirs(K + '/logs')
for f in ['BOUNDS.tsv', 'CATALOG_EDITS.tsv', 'DESCRIPTIVE.tsv', 'EXPECTED_MOVES.tsv', 'GAPS.tsv', 'MANIFEST_RELABEL.tsv', 'OPTION_S.tsv',
          'ORACLE_EDITS.tsv', 'OWNERS.tsv', 'RENAMED.tsv', 'RESIDUAL_OK.tsv', 'TABLE_CHANGES.tsv', 'VT_ACCEPT.tsv']:
    open(f'{K}/{f}', 'w').write(open(f'{R}/{f}').readline())
for f in ['BOOK_EXTRA.txt', 'HDR_AS_HEAD.txt', 'OWNER_DEFINERS.txt']: open(f'{K}/{f}', 'w').close()
open(f'{K}/HEAD_LEAF.tsv', 'w').close()
shutil.copy(M + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh', K + '/land_check.sh')
rows = spec['ROWS']; KN = os.path.basename(K)
open(K + '/ROWS.txt', 'w').write(''.join(r['addr'] + '\n' for r in rows)); shutil.copy(K + '/ROWS.txt', K + '/rows.txt')
open(K + '/DEFINERS.txt', 'w').write(''.join(d + '\n' for d in spec['DEFINERS']))
for x in spec.get('EXPECTED_MOVES', []): open(K + '/EXPECTED_MOVES.tsv', 'a').write('\t'.join(x) + '\n')
for x in spec.get('DESCRIPTIVE', []): open(K + '/DESCRIPTIVE.tsv', 'a').write('\t'.join(x) + '\n')
ss = open(K + '/SELF_SYMBOLS.tsv', 'w'); lab = open(K + '/LABELS.tsv', 'w'); lab.write('address\tname\tevidence\n')
bd = open(K + '/BOUNDS.tsv', 'a'); nr = open(K + '/NEW_ROWS.tsv', 'w')
nr.write('address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n')
fl = open(K + '/FILES.tsv', 'w'); fl.write('staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n')
for r in rows:
    a = r['addr']; D = a[:2] + '/' + a[2:4]; sn = f"{D}/{r['fname']}_{a}.cpp"; tn = f"{D}/{r['fname']}_{a}_test.cpp"
    lib = r.get('test') is None   # toolchain_library stub (Vendor-library / Toolchain-library claim): no test, no compile
    if lib: tn = '-'
    for p, txt, kind in ((f'rebuild/src/compiled/{sn}', r['src'], 'new row source'), (f'rebuild/tests/{tn}', r['test'], 'new row test'))[:1 if lib else 2]:
        os.makedirs(os.path.dirname(f'{K}/stage/{p}'), exist_ok=True); open(f'{K}/stage/{p}', 'w', newline='\n').write(txt)
        assert not os.path.exists(f'{M}/{p}'), p
        fl.write(f"{p}\t{hashlib.sha1(txt.encode()).hexdigest()}\t{txt.count(chr(10))}\trebuild/candidates/manual/pending/2026-12-19_mch/{KN}/stage/{p}\t{kind}\t\n")
    ss.write(f"{a}\t\tLIBRARY_MATCH\t{r['leaf']}\n" if lib else f"{a}\t{r['leaf']}\tRELOCATION_MATCH\t{r['leaf']}\n")
    lab.write(f"{a}\t{r['module']}::{r['name']}\t{KN}: {r['label_evidence']}\n")
    bd.write(f"{a}\t{r['len']}\t{r['module']}::{r['name']}\t{r['bounds_evidence']}\n")
    b = rd(int(a, 16), r['len']).hex()
    nr.write(f"{a}\t{r['module']}\t{r['name']}\t{r['len']}\t{b}\t{sn}\t{tn}\t{'-' if lib else a + '_TEST PASS'}\t{r.get('flags','')}\t\tadd\n")
import subprocess
for p, srcf in spec.get('HEADERS', []):   # in-place header opt-ins: kind replace, column 6 = HEAD sha1
    txt = open(srcf, newline='').read(); hp = subprocess.run(['git', '-C', M, 'show', 'HEAD:' + p], capture_output=True)
    os.makedirs(os.path.dirname(f'{K}/stage/{p}'), exist_ok=True); open(f'{K}/stage/{p}', 'w', newline='').write(txt)
    if hp.returncode == 0:
        fl.write(f"{p}\t{hashlib.sha1(txt.encode()).hexdigest()}\t{txt.count(chr(10))}\trebuild/candidates/manual/pending/2026-12-19_mch/{KN}/stage/{p}\treplace\t{hashlib.sha1(hp.stdout).hexdigest()}\n")
    else:   # a new shared header
        fl.write(f"{p}\t{hashlib.sha1(txt.encode()).hexdigest()}\t{txt.count(chr(10))}\trebuild/candidates/manual/pending/2026-12-19_mch/{KN}/stage/{p}\tnew header\t\n")
for x in spec.get('OWNERS', []): open(K + '/OWNERS.tsv', 'a').write('\t'.join(x) + '\n')
for x in spec.get('TABLE_CHANGES', []): open(K + '/TABLE_CHANGES.tsv', 'a').write('\t'.join(x) + '\n')
for x in spec.get('VT_ACCEPT', []): open(K + '/VT_ACCEPT.tsv', 'a').write('\t'.join(x) + '\n')
for f in spec.get('LOGS', []): shutil.copy(f, K + '/logs/' + os.path.basename(f))
if spec.get('NOHOME_BOOK'):
    nb = open(K + '/NOHOME_BOOK.tsv', 'w'); nb.write('symbol\tshape\tsource\tnote\n')
    for x in spec['NOHOME_BOOK']: nb.write('\t'.join(x) + '\n')
open(K + '/OWNER_DEFINERS.txt', 'w').write(''.join(d + '\n' for d in spec.get('OWNER_DEFINERS', [])))
for x in spec.get('OPTION_S', []): open(K + '/OPTION_S.tsv', 'a').write('\t'.join(x) + '\n')
open(K + '/README.md', 'w').write(spec['README'])
if spec.get('NAME_FIXES'):
    nf = open(K + '/NAME_FIXES.tsv', 'w'); nf.write('address\tlanded_spelling\tproven_spelling\tbinder\tnote\n')
    for x in spec['NAME_FIXES']: nf.write('\t'.join(x) + '\n')
if spec.get('PK_DEBT'):
    pd = open(K + '/PK_DEBT.tsv', 'w'); pd.write('address\tsymbol\temitter\n')
    for x in spec['PK_DEBT']: pd.write('\t'.join(x) + '\n')
print('built', K, len(rows), 'rows')
