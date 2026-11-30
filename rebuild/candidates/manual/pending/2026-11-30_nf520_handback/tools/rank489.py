#!/usr/bin/env python3
"""rank489.py <SELF_EDIT_CLASSES.tsv> <out dir>: self-retype family ranking (NF489, no compiles).
Rows of class signature_unique with pdb_sets both: the landed self and the one PDB overload are demangled (llvm-undname) and split into
prefix (access / static / virtual), return type, calling convention, qualified name, parameter list and trailing const. The rows are
classified by what differs:
  - TYPES_ONLY: only parameter / return types differ (prefix, convention, name, const equal), with N differing positions;
  - +ACCESS / +CONV / +CONST / +PARAMCOUNT: other parts differ too (not a pure retype; a two-edit row).
Each differing position gives a pair (stand-in type -> PDB type) and a family (shape of the change: pointer -> reference, class-key only,
stand-in class -> PDB class, integer width / sign, wchar, enum, by-value class, ...). Outputs <out>/rows.tsv (per row) and
<out>/families.tsv (family, rows, example pairs), <out>/pairs.tsv (exact type pair counts)."""
import sys, csv, re, subprocess, collections, os
src, out = sys.argv[1:3]; os.makedirs(out, exist_ok=True)
rows = [r for r in csv.DictReader(open(src), delimiter='\t') if r['class'] == 'signature_unique' and r['pdb_sets'] == 'both']
syms = []
for r in rows: syms += [r['landed_self'], r['pdb_candidate']]
dem = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True).stdout.split('\n')
D = {}
i = 0
while i < len(dem) - 1:
    if dem[i] in syms or dem[i].startswith(('?', '@', '_')):
        D[dem[i]] = dem[i + 1]; i += 2
    else: i += 1
def split_params(p):
    out, d, cur = [], 0, ''
    for ch in p:
        if ch in '<(': d += 1
        elif ch in '>)': d -= 1
        if ch == ',' and d == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out
CC = r'(__thiscall|__cdecl|__stdcall|__fastcall)'
def parse(d):
    # "public: virtual class X __thiscall Q::M(params) const"
    m = re.match(r'^(?:(public|protected|private): )?(static |virtual )?(.*?) ?' + CC + r' (.*?)\((.*)\)( const)?(?: volatile)?$', d)
    if not m: return None
    acc, sv, ret, cc, qn, params, const = m.groups()
    params = split_params(params)
    if params == ['void']: params = []
    return dict(acc=acc or '', sv=(sv or '').strip(), ret=ret.strip(), cc=cc, qn=qn, params=params, const=bool(const))
def core(t):
    t = re.sub(r'\b(class|struct|union|enum)\s+', '', t); t = t.replace(' const', '').replace('const ', '')
    return re.sub(r'\s*([*&])\s*', r'\1', t).strip()
def kind(t):
    t = t.strip()
    if t.endswith('&'): return 'ref'
    if t.endswith('*') or '* const' in t: return 'ptr'
    return 'val'
def family(a, b):
    ka, kb = kind(a), kind(b)
    ca, cb = core(a).rstrip('*&'), core(b).rstrip('*&')
    if ka != kb and ca == cb: return '%s->%s same type' % (ka, kb)
    if ka != kb: return '%s->%s other type' % (ka, kb)
    if core(a) == core(b): return '%s class-key / cv only' % ka
    ints = {'char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned int', 'long', 'unsigned long', 'bool', 'signed char', '__int64', 'unsigned __int64', 'wchar_t'}
    if ca in ints and cb in ints:
        return '%s wchar' % ka if 'wchar_t' in (ca, cb) else '%s integer %s->%s' % (ka, ca, cb)
    if re.search(r'\benum\b', b) or re.search(r'\benum\b', a): return '%s enum' % ka
    if ca in ints or cb in ints or ca in ('float', 'double') or cb in ('float', 'double'): return '%s scalar<->class' % ka
    sa = bool(re.search(r'_[0-9a-fA-F]{6,8}\b|Unproven|^Native::|Methods\b|_Retail\b|\bT\d*\b|N_[0-9a-f]+', ca))
    return '%s %s class -> PDB class' % (ka, 'stand-in' if sa else 'other')
fam = collections.Counter(); famrows = collections.defaultdict(list); pairs = collections.Counter(); per = []
for r in rows:
    A, B = D.get(r['landed_self']), D.get(r['pdb_candidate'])
    pa, pb = (parse(A) if A else None), (parse(B) if B else None)
    if not pa or not pb:
        per.append((r['address'], 'UNPARSED', '', '', '', r['landed_self'], r['pdb_candidate'])); fam['UNPARSED'] += 1; continue
    extra = []
    if pa['acc'] != pb['acc'] or pa['sv'] != pb['sv']: extra.append('ACCESS')
    if pa['cc'] != pb['cc']: extra.append('CONV')
    if pa['const'] != pb['const']: extra.append('CONST')
    if pa['qn'] != pb['qn']: extra.append('NAME')
    if len(pa['params']) != len(pb['params']): extra.append('PARAMCOUNT')
    diffs = []
    if pa['ret'] != pb['ret']: diffs.append(('ret', pa['ret'], pb['ret']))
    if 'PARAMCOUNT' not in extra:
        for k, (x, y) in enumerate(zip(pa['params'], pb['params'])):
            if x != y: diffs.append(('p%d' % k, x, y))
    fams = sorted({('ret ' if d[0] == 'ret' else '') + family(d[1], d[2]) for d in diffs})
    cls = 'TYPES_ONLY' if not extra else '+' + '+'.join(extra)
    for d in diffs: pairs[(d[1], d[2])] += 1
    key = (cls, ' | '.join(fams) if len(fams) else '(none)')
    fam[key] += 1; famrows[key].append(r['address'])
    per.append((r['address'], cls, str(len(diffs)), ' | '.join(fams), ' ; '.join('%s: %s -> %s' % d for d in diffs), r['landed_self'], r['pdb_candidate']))
with open(out + '/rows.tsv', 'w') as o:
    o.write('address\tclass\tn_diff\tfamilies\tdiffs\tlanded_self\tpdb_candidate\n')
    for p in per: o.write('\t'.join(p) + '\n')
with open(out + '/families.tsv', 'w') as o:
    o.write('class\tfamilies\trows\texample_rows\n')
    for k, n in fam.most_common():
        if k == 'UNPARSED': o.write('UNPARSED\t\t%d\t\n' % n); continue
        o.write('%s\t%s\t%d\t%s\n' % (k[0], k[1], n, ','.join(famrows[k][:6])))
with open(out + '/pairs.tsv', 'w') as o:
    o.write('count\tstandin_type\tpdb_type\n')
    for (x, y), n in pairs.most_common(): o.write('%d\t%s\t%s\n' % (n, x, y))
print('rows', len(rows), 'TYPES_ONLY', sum(n for k, n in fam.items() if k != 'UNPARSED' and k[0] == 'TYPES_ONLY'), 'UNPARSED', fam['UNPARSED'])
