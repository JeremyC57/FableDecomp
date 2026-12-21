# tinst_kit_a1.py (AUTO1 copy of LF22 tinst_kit.py: kit inputs in $S/auto1/kits_in, sources from tinst3 <T>.<form>.cpp in AUTO1_WORK,
#   tree wt_gen4, helper-form rows get a rule-3 Homes note) KIT RESULTS.jsonl TIER [--drop A,B,..] : turn FZ2 tinst.py passes into a hand-kit input dir $S/p9_lf3/kits/KIT
# (KIT.tsv, src/<T>.cpp, DESCRIPTIVE.add, POST_BUILD.sh, HAND_ADD.tsv, META.json, LOCAL_MODEL_CLEANUP.tsv for tier B).
# The kit outputs (README, FILES, EXPECTED_MOVES, ORACLE_EDITS, SELF_SYMBOLS ...) come from respell_batch build (mk_lf10.sh).
# Sources: $S/fz2/tinst_head/<T>.cpp (generated at the tree in $S/fz2/tree/.rev). Rows: status MATCH / RELOCATION_MATCH and ident_B only.
import sys, os, json, re, glob, shutil, subprocess
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
kit, res, tier = sys.argv[1:4]
drop = set(sys.argv[sys.argv.index('--drop') + 1].split(',')) if '--drop' in sys.argv else set()
K = S + '/auto1/kits_in/' + kit
GW = os.environ.get('AUTO1_WORK', S + '/auto1/work/tinst3')
rev = subprocess.run(['git','-C',S+'/wt_gen4','rev-parse','--short=10','HEAD'],capture_output=True,text=True).stdout.strip()
base = json.load(open(os.environ.get('BASEJSON', S + '/p9_lf22/base_ref.json')))
TREE = S + '/wt_gen4'
def rowsrc(a):
    g = glob.glob(TREE + '/rebuild/src/compiled/*/*/*_%s.cpp' % a); return g[0] if g else None
def leafname(f):
    if not f: return '?'
    for l in open(f, errors='replace'):
        m = re.match(r'//\s*Leaf:\s*(\S+)', l)
        if m: return m.group(1)
    return '?'
def bname(a):
    f = rowsrc(a); x = leafname(f)
    d = subprocess.run(['llvm-undname', x], capture_output=True, text=True).stdout.split('\n')
    d = d[1].strip() if len(d) > 1 and x.startswith('?') else x
    m = re.search(r'([\w:~<>, *&]+?)\(', re.sub(r'^(public|private|protected): ', '', d))
    return (m.group(1).split(' ')[-1] if m else d)[:90]
HDRS = {}
for h in glob.glob(TREE + '/rebuild/include/engine/*.h'):
    b = os.path.basename(h)[:-2]; HDRS.setdefault(b, 'engine/' + b + '.h'); HDRS.setdefault(b.split('_')[-1], 'engine/' + b + '.h')
def local_models(src):
    out = []
    for m in re.finditer(r'\b(class|struct)\s+(\w+)\s*(?::[^{;()]*)?\{', src):
        n = m.group(2)
        if n in HDRS and (n, HDRS[n]) not in out: out.append((n, HDRS[n]))
    return out
R = []
for l in open(res):
    r = json.loads(l)
    if r.get('status') not in ('MATCH', 'RELOCATION_MATCH') or not r.get('ident_B') or r['T'] in drop: continue
    if not os.path.exists(r.get('work', GW) + '/%s.%s.cpp' % (r['T'], r.get('form','tmpl'))): continue
    if os.environ.get('AUTO1_ONLY') and r['T'] not in open(os.environ['AUTO1_ONLY']).read().split(): continue
    R.append(r)
if os.path.exists(K + '/src'): shutil.rmtree(K + '/src')
os.makedirs(K + '/src', exist_ok=True)
homes = []
kt = ['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; de = []; ev = {}; bs = {}; lm = []; moves = []
for r in R:
    T, B, X = r['T'], r['B'], r['X']
    rec = base.get(T) or {}
    old = rec.get('self_leaf', '?'); st = rec.get('status', '?'); pdb = rec.get('pdb_spelling') or ''
    proven = (X == pdb)
    bn = bname(B)
    body = open(r.get('work', GW) + '/%s.%s.cpp' % (T, r.get('form','tmpl')), errors='replace').read().rstrip('\n')
    d = subprocess.run(['llvm-undname', X], capture_output=True, text=True).stdout.split('\n')[1].strip()
    if proven:
        idl = ['// Name (PDB, %s): the retail caller 0x%s (%s) binds this address under this spelling (census) and the' % (rec.get('pdb_sets', 'pdb'), B.upper(), bn),
               '//   tracker\'s PDB name set spells it so.']
    else:
        idl = ['// Identity (LF22, %s; best evidence, one source): the retail caller 0x%s (%s) binds this address under' % (kit, B.upper(), bn),
               '//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name',
               '//   set lists this instance (descriptive_names basis one-source:caller-binding).']
    hdr = ['// %s' % d[:200],
           '// Leaf: ' + X,
           '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s; %s, and the COMDAT is identical (bytes, relocation names) to the caller\'s copy.' % (T.upper(), r['status'])] + idl + [
           '//   Was the stand-in spelling %s.' % (old[:110] + ('...' if len(old) > 110 else '')),
           '// Model: the caller 0x%s\'s own declarations (its directives, forward declarations and type definitions, no function bodies) and one' % B.upper(),
           ('//   explicit instantiation of the member (FZ2 template-instance generator, AUTO1 tinst3; generated at %s).' % rev if r.get('form','tmpl')=='tmpl' else
            '//   a scaffolding helper that emits the header inline member as a pick-any COMDAT (rule 3 inline + scaffolding helper home, the\n//   0x0041C780 form; AUTO1 tinst3 helper form; generated at %s).' % rev)]
    if r.get('form') == 'helper': homes.append('0x%s\t%s\tinline + scaffolding helper (rule 3, 0x0041C780 form)\tcopies retired: none (binder copies stay identical pick-any)' % (T.upper(), X))
    if tier == 'B':
        for n, h in local_models(body): lm.append('%s\t%s\t%s' % (T, n, h))
        hdr.append('// Cleanup: carries the caller\'s row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).')
    open(K + '/src/%s.cpp' % T, 'w').write('\n'.join(hdr) + '\n' + body + '\n')
    kt.append('%s\tLF22\trespell\tX_self\tself_other\t%s\t%s\t' % (T, X, T))
    if not proven:
        de.append('add\t%s\t%s\tone-source:caller-binding\tthe retail caller 0x%s (%s) binds this address under this spelling (census) and emits an identical pick-any copy; no PDB set lists this instance; was the stand-in %s' % (T, X, B.upper(), bn, old[:80]))
        bs[T] = 'descriptive'
    else:
        bs[T] = 'pdb'
    ev[T] = 'Caller 0x%s (%s) binds 0x%s as %s and emits a pick-any copy byte-identical to the generated self (%s). Was %s.' % (B.upper(), bn, T.upper(), X[:160], r['status'], old[:100])
open(K + '/KIT.tsv', 'w').write('\n'.join(kt) + '\n')
open(K + '/DESCRIPTIVE.add', 'w').write('\n'.join(de) + ('\n' if de else ''))
if not os.path.exists(K + '/HAND_ADD.tsv'): open(K + '/HAND_ADD.tsv', 'w').write('')
pb = open(S + '/auto1/tools/POST_BUILD2.sh').read()
open(K + '/POST_BUILD.sh', 'w').write(pb); os.chmod(K + '/POST_BUILD.sh', 0o755)
meta = json.load(open(K + '/META.in')) if os.path.exists(K + '/META.in') else {}
W1 = 'zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen seventeen eighteen nineteen'.split()
W10 = 'x x twenty thirty forty fifty sixty seventy eighty ninety'.split()
def words(n):
    if n < 20: return W1[n]
    if n < 100: return W10[n // 10] + ('-' + W1[n % 10] if n % 10 else '')
    return W1[n // 100] + ' hundred' + (' and ' + words(n % 100) if n % 100 else '')
for k_ in ('title', 'body'):
    if k_ in meta: meta[k_] = meta[k_].replace('{N}', words(len(R)).capitalize() if meta[k_].startswith('{N}') else words(len(R)))
if homes: meta.setdefault('notes', []).append('Homes (rule 3, inline + scaffolding helper form): ' + '; '.join(h.split('\t')[0] for h in homes)); open(K + '/HOMES.tsv', 'w').write('address\tsymbol\tform\tcopies\n' + '\n'.join(homes) + '\n')
meta.update({'evidence': ev, 'basis': bs, 'rows_count': len(R), 'link_count': len(R)})
json.dump(meta, open(K + '/META.json', 'w'), indent=1)
if tier == 'B':
    keep = set(r['T'] for r in R)
    if os.path.exists(K + '/LOCAL_MODEL_CLEANUP.extra'):   # pairs the build's header gate named that the class regex missed
        lm += [l for l in open(K + '/LOCAL_MODEL_CLEANUP.extra').read().splitlines() if l.split('\t')[0] in keep and l not in lm]
    open(K + '/LOCAL_MODEL_CLEANUP.tsv', 'w').write('address\tclass\theader\n' + '\n'.join(lm) + ('\n' if lm else ''))
open(K + '/ROWS.gen', 'w').write('\n'.join(r['T'] for r in R) + '\n')
print(kit, len(R), 'rows;', sum(1 for v in bs.values() if v == 'pdb'), 'PDB-named')
