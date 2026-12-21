#!/usr/bin/env python3
"""xclass_thin.py OUT.tsv : xclass.py for thin-home rows the generator could not build (AUTO1 run 2). xclass.tsv covers only rows with
a generated source; for a thin home the unit is the binder's own row source, so the caller spelling X is classified against that text:
pdb / hdr / real_local / madeup (an identifier the binder's text defines that is not a PDB type name, or an address token)."""
import sys, os, re, csv, json, subprocess, glob
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; R = '/home/user/FableDecomp'
dst = os.path.abspath(sys.argv[1]); sys.path.insert(0, R + '/tools/decomp_pipeline'); os.chdir(R)
import naming_status as NS
ps = NS.pdb_sets(); tok = set()
for s in ps:
    for m in re.findall(r'([A-Za-z_]\w*)@', s):
        for k in range(0, min(5, len(m))): tok.add(m[k:])
for h in glob.glob(R + '/rebuild/include/**/*', recursive=True):
    if os.path.isfile(h):
        try: tok.update(re.findall(r'\b(?:struct|class|union|enum|namespace)\s+([A-Za-z_]\w*)', open(h, errors='replace').read()))
        except OSError: pass
INTEL = re.compile(r'^(?:I|Is|Iu|F)\d+vec\d+$|^M\d+$')
KW = set('class struct union enum const volatile unsigned signed int char short long float double void bool __int64 wchar_t __thiscall __fastcall __cdecl __stdcall public private protected virtual static operator std'.split())
def und(sym):
    o = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.strip().split('\n')
    return o[1] if len(o) > 1 and 'error' not in o[1] else ''
def strip(t): return re.sub(r'/\*.*?\*/', '', re.sub(r'//[^\n]*', '', t), flags=re.S)
have = set(r['address'] for r in csv.DictReader(open(S + '/auto1/work/xclass.tsv'), delimiter='\t'))
w = open(dst, 'w'); w.write('address\txclass\tlocal_idents\tmadeup_idents\n'); import collections; c = collections.Counter()
for l in open(S + '/auto1/work/probe3.jsonl'):
    r = json.loads(l); a = r['T']
    if a in have or r.get('status') not in ('MATCH', 'RELOCATION_MATCH'): continue
    g = glob.glob(R + '/rebuild/src/compiled/*/*/*_%s.cpp' % r['B']); t = strip(open(g[0], errors='replace').read()) if g else ''
    X = r['X']; ids = [i for i in dict.fromkeys(re.findall(r'[A-Za-z_]\w*', und(X))) if i not in KW]
    loc = [i for i in ids if re.search(r'\b(?:struct|class|union|enum|namespace)\s+' + re.escape(i) + r'\b\s*(?::[^;{]*)?\{', t) or re.search(r'\btypedef\b[^;]*\b' + re.escape(i) + r'\s*;', t)]
    mad = [i for i in ids if re.fullmatch(r'N[0-9a-fA-F]{8}', i) or re.search(r'_[0-9a-fA-F]{8}$', i) or (i in loc and i not in tok and not INTEL.match(i))]
    if NS.STANDIN.search(X) and not mad: mad = ['(tracker stand-in token)']
    xc = 'pdb' if (X in ps or NS.norm(X) in ps) else ('madeup' if mad else ('real_local' if loc else 'hdr'))
    c[xc] += 1; w.write('\t'.join([a, xc, ','.join(loc), ','.join(mad)]) + '\n')
print(dict(c))
