#!/usr/bin/env python3
"""xclass.py TIER.tsv RESULTS.jsonl OUT.tsv : what the caller spelling X rests on (AUTO1 run 2). tier.py's A / A_local split missed
address-named namespaces (N0052b9d0::fill<N0052b9d0::Element>), so "tier A = header-made spelling" was overstated.
  pdb        X is a PDB-set spelling
  hdr        every scope / type identifier of X comes from an #include (shared header) or std: a header-made spelling
  real_local some identifier is defined in the generated row text itself (a model copied from the binder) and all such names are PDB
             type names (struct_layouts_egor / PDB-set tokens): the spelling is plausibly retail's, the model is row-local
  madeup     an identifier defined in the row text is not a PDB type name, or carries an address token (N<8 hex>, _<8 hex>) or a
             tracker stand-in token: the spelling is the binder's invention (a consistent stand-in, not a retail-style name)
Writes address, xclass, the made-up / local identifiers. Reads the repo read-only."""
import sys, os, re, csv, json, subprocess
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; R = '/home/user/FableDecomp'
src, res, dst = [os.path.abspath(x) for x in sys.argv[1:4]]
sys.path.insert(0, R + '/tools/decomp_pipeline'); os.chdir(R)
import naming_status as NS
ps = NS.pdb_sets()
tok = set()
for s in ps:   # class / namespace names in a decorated name end in '@' and carry type-code prefixes (V, U, W4, PAV ...): add the token with 0-4 leading characters stripped
    for m in re.findall(r'([A-Za-z_]\w*)@', s):
        for k in range(0, min(5, len(m))): tok.add(m[k:])
try:
    for l in open(R + '/ghidra_out/struct_layouts_egor.tsv', errors='replace'):
        tok.update(re.findall(r'[A-Za-z_]\w*', l.split('\t')[0]))
except OSError: pass
import glob
for h in glob.glob(R + '/rebuild/include/**/*', recursive=True):   # names the shared include tree declares (STLport helper types and so on) are real names too
    if os.path.isfile(h):
        try: tok.update(m for m in re.findall(r'\b(?:struct|class|union|enum|namespace)\s+([A-Za-z_]\w*)', open(h, errors='replace').read()))
        except OSError: pass
INTEL = re.compile(r'^(?:I|Is|Iu|F)\d+vec\d+$|^M\d+$')   # VC7.1 <dvec.h> / <ivec.h> class library names (toolchain headers)
KW = set('class struct union enum const volatile unsigned signed int char short long float double void bool __int64 wchar_t __thiscall __fastcall __cdecl __stdcall public private protected virtual static operator std'.split())
def und(sym):
    o = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.strip().split('\n')
    return o[1] if len(o) > 1 and 'error' not in o[1] else ''
def strip(t):
    t = re.sub(r'//[^\n]*', '', t); return re.sub(r'/\*.*?\*/', '', t, flags=re.S)
work = {}
for l in open(res):
    r = json.loads(l); work[r['T']] = r.get('work', S + '/auto1/work/tinst3')
w = open(dst, 'w'); w.write('address\ttier\txclass\tlocal_idents\tmadeup_idents\n'); import collections; c = collections.Counter()
for r in csv.DictReader(open(src), delimiter='\t'):
    if r['clean'] != 'y': continue
    a, X = r['address'], r['X']; f = '%s/%s.%s.cpp' % (work.get(a, ''), a, r['form'])
    t = strip(open(f, errors='replace').read()) if os.path.exists(f) else ''
    ids = [i for i in dict.fromkeys(re.findall(r'[A-Za-z_]\w*', und(X))) if i not in KW]
    loc = [i for i in ids if re.search(r'\b(?:struct|class|union|enum|namespace)\s+' + re.escape(i) + r'\b\s*(?::[^;{]*)?\{', t) or re.search(r'\btypedef\b[^;]*\b' + re.escape(i) + r'\s*;', t)]
    mad = [i for i in ids if re.fullmatch(r'N[0-9a-fA-F]{8}', i) or re.search(r'_[0-9a-fA-F]{8}$', i) or (i in loc and i not in tok and not INTEL.match(i))]
    if NS.STANDIN.search(X) and not mad: mad = ['(tracker stand-in token)']
    xc = 'pdb' if (X in ps or NS.norm(X) in ps) else ('madeup' if mad else ('real_local' if loc else 'hdr'))
    c[(r['tier'], xc)] += 1
    w.write('\t'.join([a, r['tier'], xc, ','.join(loc), ','.join(mad)]) + '\n')
for k, n in sorted(c.items()): print(k, n)
