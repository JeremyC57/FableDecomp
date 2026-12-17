#!/usr/bin/env python3
# ep_build7.py (EP7: ep_build6 + anonymous-namespace statics: X without ?A0x scopes, the PDBs' anonymous atexit proc form, no
#   DATUM_WITNESSES line for an anonymous datum: the thunk closes through its own table binding under R10 agree_proc)
# ep_build.py KIT DATUMS.txt : write an initializer / atexit pair kit (PLAN4 ruling R1) into $S/p4b/kits/KIT from the EP0 screen and precheck.
# Run from a clean worktree root at the tip (FABLE_ROOT = it). Per datum: the stand-in thunk row's source becomes an Option S thin row that
# #includes the initializer's file (Leaf `_$E2`), its test a self-contained behaviour model; both rows are owners; OPTION_S thunk -> initializer;
# the stand-in datum spelling whose last binder is the thunk row is deleted from reloc_bindings; the thunk's oracle name takes the PDB proc
# name `dynamic atexit destructor for 'X'' where Ego_r and FableWin both list it in objects of the same basename. EXPECTED_MOVES is NOT
# written here (it comes from the tracker dry run).
import os, re, sys, json, hashlib, collections
S = os.environ['S']; R = os.getcwd()
KIT, DL = sys.argv[1], sys.argv[2]
KD = f'{S}/p4c/kits/{KIT}'; ADV = f'rebuild/candidates/manual/pending/2026-12-15_plan3/{KIT}'
want = [l.split()[0] for l in open(DL) if l.strip() and not l.startswith('#')]
scr = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(os.environ.get('EP_SCREEN', f'{S}/p4b/ep0/SCREEN.tsv')).read().splitlines()[1:]}
pre = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(os.environ.get('EP_PRECHECK', f'{S}/p4b/ep0/PRECHECK.tsv')).read().splitlines()[1:]}
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
orc = {l.split('\t')[0]: l.split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8').read().splitlines()[1:]}
procs = collections.defaultdict(lambda: collections.defaultdict(list))
for k, fn in (('egor', 'ghidra_out/egor_obj_functions.tsv'), ('fablewin', 'ghidra_out/fablewin_obj_functions.tsv')):
    for l in open(fn, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 5 and "dynamic atexit destructor for '" in q[5]: procs[k][q[5]].append((q[0], q[1]))
sha = lambda b: hashlib.sha1(b).hexdigest()
def leaf_of(path):
    m = re.search(r'^// Leaf:\s*(\S+)', open(path, encoding='utf-8', errors='replace').read(), re.M); return m.group(1) if m else ''
os.makedirs(KD + '/stage', exist_ok=True); os.makedirs(KD + '/logs', exist_ok=True)
files, owners, opt, leq, tch, oed, info, skipped, dw = [], [], [], [], [], [], [], [], []
for d in want:
    s, p = scr[d], pre[d]
    ini, thk = s[1], s[2]
    if s[3] != 'EQ': skipped.append((d, 'screen ' + s[3])); continue
    if p[9] != '-' or p[8] != '-' or p[10] != '-' or p[11] != '-': skipped.append((d, 'includer / copy / pending kit')); continue
    det = json.loads(s[5]); rel = [x.split('->')[0] for x in det['relocs']]
    _dat = [x for x in rel if re.match(r'^\?[^@?]+@(?:[^@]+@)*@[0-4]', x)]
    _fn = [x for x in rel if x not in _dat and x != '??_I@YGXPAXIHP6EX0@Z@Z']   # EP6: the datum is the data relocation, the destructor the last function one
    datum_sym = _dat[0]; dtor_sym = _fn[-1] if _fn else (rel[-1] if rel[-1] not in _dat else 'inline destructor (no call)')
    ini_txt = open('rebuild/src/compiled/' + ent[ini]['Source'], encoding='utf-8').read()
    # the PDB atexit proc of this static: the initializer's own name line, or the datum symbol's demangled scope
    cands = [n for n in procs['egor'] if n in procs['fablewin']]
    X = None
    m = re.search(r"^\?([^@]+)@((?:[^@]+@)*)@", datum_sym)
    if m:
        parts = [m.group(1)] + [x for x in m.group(2).split('@') if x and not x.startswith('?A0x')]   # EP7: anonymous scopes dropped (R10 X)
        X = '::'.join(reversed(parts[1:])) + ('::' if len(parts) > 1 else '') + parts[0]
    base = lambda o: o.replace('\\', '/').split('/')[-1].lower()
    forms = [f"`dynamic atexit destructor for '{X}''"] if X else []
    if X and '?A0x' in datum_sym: forms.insert(0, f"`anonymous namespace'::`dynamic atexit destructor for '{X}''")   # EP7: the PDBs' anonymous form
    if X and '::' in X: forms.append(X.rsplit('::', 1)[0] + f"::`dynamic atexit destructor for '{X.rsplit('::', 1)[1]}''")   # the PDBs' scoped form
    pname, eg, fw, pdb_ok = (forms[0] if forms else None), [], [], False
    for f in forms:
        e1, f1 = procs['egor'].get(f, []), procs['fablewin'].get(f, [])
        if len(e1) == 1 and len(f1) == 1 and base(e1[0][0]) == base(f1[0][0]): pname, eg, fw, pdb_ok = f, e1, f1, True; break
    tsrc = 'rebuild/src/compiled/' + ent[thk]['Source']; ttest = 'rebuild/tests/' + ent[thk]['TestSource']
    head_leaf = leaf_of(tsrc)
    if not head_leaf:   # no `// Leaf:` line at HEAD: the row's graded self symbol (self_symbols.tsv)
        ss = [l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace') if l.startswith(thk + '\t')]
        head_leaf = ss[0] if ss else ''
    # head relocations of the stand-in thunk (census pairs, PRECHECK column 6)
    hp = [x.rsplit('@', 1)[0] for x in p[5].split(';')]
    h_obj = [x for x in hp if 'AutoTiny' in x and ('Object' in x or 'Objects' in x)]
    h_dtor = [x for x in hp if x not in h_obj]
    last = p[6]
    retail = orc[thk][3] if thk in orc else ''
    n = int(orc[thk][2]) if thk in orc else 0
    hexb = ' '.join(retail[i:i + 2] for i in range(0, len(retail), 2))
    name_line = (f"// Name: Ego_r.pdb {eg[0][0]} proc {eg[0][1]} / FableWin.pdb {fw[0][0]} proc {fw[0][1]}: {pname} (two PDBs; the objects agree)."
                 if pdb_ok else f"// Name: no PDB atexit proc found for {X}; the row keeps its oracle name.")
    src = f"""// {pname if pdb_ok else 'dynamic atexit destructor of ' + str(X)} -- destroys the static {X} at exit ({dtor_sym})
// Leaf: _$E2
// Retail: Fable.exe @ 0x{thk.upper()}, {n} bytes: {hexb} (the `_$E2` the initializer row 0x{ini.upper()} registers with _atexit).
{name_line}
//   The static: {datum_sym} (0x{d.upper()}), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit {KIT}; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x{ini.upper()}'s unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in ({head_leaf}, {', '.join(hp)}).
#include "../src/compiled/{ent[ini]['Source']}"
"""
    pp = ent[thk]['PassPattern']
    if det.get('e2_len') in (32, 23, 71):   # EP6: the array shapes (32 B loop, 23 B `??_I` vector destructor iterator, 71 B inline counted-pointer loop)   # the 32-byte array shape: `_$E2` walks the static array backwards, one destructor call per element
        tst = f"""// Behaviour model of {pname if pdb_ok else 'the dynamic atexit destructor of ' + str(X)} (row 0x{thk.upper()}, _$E2): the static array that the
// initializer 0x{ini.upper()} constructs is destroyed at exit, element by element from the last to the first (retail's 32-byte loop). Self-contained
// model of the shape (the row object is the initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_order[3]; static int g_count = 0;
struct StaticStringModel {{ int id; ~StaticStringModel() {{ if (g_count < 3) g_order[g_count] = id; ++g_count; }} }};
static StaticStringModel g_array[3] = {{ {{0}}, {{1}}, {{2}} }};
int main()
{{
    int ok = (g_count == 0);
    for (StaticStringModel* p = g_array + 3; p != g_array; ) {{ --p; p->~StaticStringModel(); }}   // what `_$E2` does at exit
    ok = ok && g_count == 3 && g_order[0] == 2 && g_order[1] == 1 && g_order[2] == 0;
    std::printf(ok ? "{pp}\\n" : "{pp.replace('PASS', 'FAIL')}\\n");
    return ok ? 0 : 1;
}}
"""
    else:
      tst = f"""// Behaviour model of {pname if pdb_ok else 'the dynamic atexit destructor of ' + str(X)} (row 0x{thk.upper()}, _$E2): the static that the
// initializer 0x{ini.upper()} constructs is destroyed once by its atexit destructor. Self-contained model of the shape (the row object is the
// initializer's TU, an Option S thin row; its leaf bytes and relocations are graded against retail).
#include <cstdio>
static int g_destroyed = 0;
struct StaticStringModel {{ const char* text; StaticStringModel(const char* s) : text(s) {{ }} ~StaticStringModel() {{ ++g_destroyed; text = 0; }} }};
static StaticStringModel g_static("x");
int main()
{{
    int ok = (g_destroyed == 0 && g_static.text != 0);
    g_static.~StaticStringModel();                     // what `_$E2` does at exit: the destructor on the static, once
    ok = ok && g_destroyed == 1 && g_static.text == 0;
    std::printf(ok ? "{pp}\\n" : "{pp.replace('PASS', 'FAIL')}\\n");
    return ok ? 0 : 1;
}}
"""
    for path, txt in ((tsrc, src), (ttest, tst)):
        b = txt.encode(); dst = f'{KD}/stage/{path}'; os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(b)
        files.append((path, sha(b), str(txt.count('\n')), f'{ADV}/stage/{path}', 'replace', sha(open(path, 'rb').read())))
    hh = hashlib.sha1(src.encode() + open('rebuild/src/compiled/' + ent[ini]['Source'], 'rb').read()).hexdigest()   # naming_status.row_sha1: thin file + owner
    if '?A0x' not in datum_sym: dw.append((thk, d, datum_sym, hh, f'{KIT}: the thin row\'s compiled _$E2 binds this datum (reloc_identity, EP0 screen); R501-1; hash = naming_status.row_sha1 (thin file + owner, R503-6)'))
    owners += [(thk, '_$E2'), (ini, '_$E1')]
    opt.append((thk, ini))
    leq.append((thk, head_leaf, '_$E2', h_obj[0] if h_obj else '', datum_sym))
    if h_dtor: leq.append((thk, head_leaf, '_$E2', h_dtor[0], dtor_sym))
    for x in last.split(';'):
        if x == '-': continue
        mm = re.match(r'(.*)@([0-9a-f]{8})\(table:([^)]*)\)$', x)
        sym, tg, wit = mm.group(1), mm.group(2), mm.group(3)
        if sym in rel: info.append(f'{thk}: last-binder spelling {sym} is still bound by the thin row\'s _$E2 (kept)'); continue
        if wit == thk: tch.append(('delete', sym, tg, thk, f'{KIT}: the stand-in thunk row 0x{thk.upper()} was the last binder; it now compiles the initializer 0x{ini.upper()}\'s TU and binds {datum_sym}'))
        else: info.append(f'{thk}: last-binder spelling {sym} has table witness {wit}, not deleted')
    if pdb_ok and thk in orc and orc[thk][1] != pname: oed.append((thk, 'name', orc[thk][1], pname))
    info.append(f'{d}\t{ini}\t{thk}\t{datum_sym}\t{dtor_sym}\t{"pdb" if pdb_ok else "nopdb"}\t{X}')
def W(fn, hdr, rs): open(f'{KD}/{fn}', 'w').write(hdr + ''.join('\t'.join(str(x) for x in r) + '\n' for r in rs))
W('DATUM_WITNESSES.tsv', 'row\tdatum_target\tsymbol\trow_sha1\tnote\n', dw)
if os.environ.get('EP_STAGE_DW') == '1':   # option (a) measurement: stage the oracle table itself, add-only
    pth = 'rebuild/oracles/datum_witnesses.tsv'; old = open(pth, 'rb').read(); new = old + b''.join(('\t'.join(r) + '\n').encode() for r in dw)
    dst = f'{KD}/stage/{pth}'; os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(new)
    files.append((pth, sha(new), str(new.count(b'\n')), f'{ADV}/stage/{pth}', 'replace', sha(old)))
W('FILES.tsv', 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n', files)
W('OWNERS.tsv', 'address\tleaf\n', owners)
W('OPTION_S.tsv', 'thin\tparent\n', opt)
W('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n', leq)
W('TABLE_CHANGES.tsv', 'action\tsymbol\ttarget\twitness\tnote\n', tch)
W('ORACLE_EDITS.tsv', 'address\tfield\told\tnew\n', oed)
empty = {'BOUNDS.tsv': 'start\tlength\tname\tevidence\n', 'CATALOG_EDITS.tsv': 'address\tfield\told\tnew\n', 'DESCRIPTIVE.tsv': 'action\taddress\tsymbol\tbasis\tnote\n',
         'GAPS.tsv': 'host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes\n', 'LABELS.tsv': 'address\tname\tevidence\n',
         'LEFT.tsv': 'owner\ttarget\tX\tP\treason\n', 'MANIFEST_RELABEL.tsv': 'address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n',
         'NEW_ROWS.tsv': 'address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n', 'RENAME.tsv': '', 'RENAMED.tsv': '',
         'RESIDUAL_OK.tsv': 'symbol\treason\n', 'SELF_SYMBOLS.tsv': '', 'T3_ADD.tsv': 'source\taddress\tunit\treason\n', 'VT_ACCEPT.tsv': 'address\tverdict\n',
         'BOOK_EXTRA.txt': '', 'DEFINERS.txt': '', 'HDR_AS_HEAD.txt': '', 'OWNER_DEFINERS.txt': '', 'ROWS.txt': '', 'rows.txt': ''}
for f, h in empty.items():
    if not os.path.exists(f'{KD}/{f}'): open(f'{KD}/{f}', 'w').write(h)
if not os.path.exists(f'{KD}/EXPECTED_MOVES.tsv'): open(f'{KD}/EXPECTED_MOVES.tsv', 'w').write('address\tfrom\tto\n')
open(f'{KD}/land_check.sh', 'w').write(open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.stub.sh').read())
open(f'{KD}/logs/pairs.tsv', 'w').write('datum\tinitializer\tthunk\tdatum_symbol\tdestructor\tname\tX\n' + '\n'.join(x for x in info if '\t' in x) + '\n')
print('pairs', len(opt), 'skipped', skipped, 'table deletes', len(tch), 'oracle edits', len(oed)); print(*[x for x in info if '\t' not in x], sep='\n')
