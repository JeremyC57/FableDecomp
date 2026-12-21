# mkkit.py KIT ROWS.tsv : write $S/p9_lf3/kits/KIT (KIT.tsv, src/, DESCRIPTIVE.add, POST_BUILD.sh, HAND_ADD.tsv, META.json)
# ROWS.tsv columns: addr  what(one-line C++ member)  size  grade  binders("0x.. (Name); 0x.. (Name)")  support(optional)
# probe source: p/<addr>.cpp (first line `// Leaf: X`); old self spelling from the latest gate base.json
import sys, os, json, csv, shutil
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
kit, rows = sys.argv[1], sys.argv[2]
base = json.load(open(os.environ.get('BASEJSON', S + '/p9_lf22/base_ref.json')))
K = S + '/p9_lf3/kits/' + kit
H = os.environ.get('HDRNAME', 'stlport/fable_map.h')
os.makedirs(K + '/src', exist_ok=True)
kt = ['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
de = []; ev = {}; bs = {}
R = [l.rstrip('\n').split('\t') for l in open(rows) if l.strip() and not l.startswith('#')]
for r in R:
    a, what, size, grade, binders = r[:5]; sup = r[5] if len(r) > 5 else ''
    p = open(S + '/p9_lf22/p/%s.cpp' % a).read().split('\n')
    leaf = p[0].split('Leaf:')[1].strip(); body = '\n'.join(p[1:]).strip('\n')
    old = (base.get(a) or {}).get('self_leaf', '?')
    local = 'row-local' in sup
    basis = 'one-source:caller-binding (row-local model)' if local else 'one-source:caller-binding'
    idl = ('//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers\'\n'
           '//   (descriptive_names basis %s).' % basis)
    hdr = ['// %s -- STLport 4.6 (%s), explicit instantiation' % (what, H),
           '// Leaf: ' + leaf,
           '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %s bytes; %s at HEAD of this kit.' % (a.upper(), size, grade),
           '// Identity (LF22, %s; best evidence, one source): the retail caller(s) %s bind this' % (kit, binders),
           idl]
    if sup: hdr.append('//   Support: ' + sup)
    hdr += ['//   Was the stand-in spelling %s.' % (old[:110] + ('...' if len(old) > 110 else '')),
            '//   The body is the shared header\'s STLport member; the explicit instantiation emits it as its own COMDAT.']
    open(K + '/src/%s.cpp' % a, 'w').write('\n'.join(hdr) + '\n' + body + '\n')
    kt.append('%s\tLF22\trespell\tX_self\tself_other\t%s\t%s\t' % (a, leaf, a))
    de.append('add\t%s\t%s\t%s\tthe retail caller(s) %s bind this address under this spelling (census); no PDB set lists this STLport instance; was the stand-in %s' % (a, leaf, basis, binders, old[:80]))
    ev[a] = 'Caller(s) %s bind 0x%s as %s; body = %s (shared %s explicit instantiation, %s). Was %s.%s' % (binders, a.upper(), leaf, what, H, grade, old[:100], (' Support: ' + sup) if sup else '')
    bs[a] = 'descriptive'
open(K + '/KIT.tsv', 'w').write('\n'.join(kt) + '\n')
open(K + '/DESCRIPTIVE.add', 'w').write('\n'.join(de) + '\n')
(os.path.exists(K + '/HAND_ADD.tsv') or open(K + '/HAND_ADD.tsv', 'w').write(''))
shutil.copy(S + '/p9_lf22/POST_BUILD2.sh', K + '/POST_BUILD.sh'); os.chmod(K + '/POST_BUILD.sh', 0o755)
meta = json.load(open(K + '/META.in')) if os.path.exists(K + '/META.in') else {}
meta.update({'evidence': ev, 'basis': bs, 'rows_count': len(R), 'link_count': len(R)})
json.dump(meta, open(K + '/META.json', 'w'), indent=1)
print(kit, len(R), 'rows')
