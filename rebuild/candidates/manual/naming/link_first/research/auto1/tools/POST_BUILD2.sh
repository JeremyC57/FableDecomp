#!/bin/bash
# POST_BUILD.sh OUT (LF22): append DESCRIPTIVE.add lines to OUT/DESCRIPTIVE.tsv; rewrite OUT/EXPECTED_MOVES.tsv from the build's own tracker
# runs (_work/base.json -> _work/after.json), reading agree_std as agree_descriptive for rows the kit gives a descriptive_names line
# (the gate applies DESCRIPTIVE before its tracker run; the build's run does not). Copies LOCAL_MODEL_CLEANUP.tsv when present.
D=$(dirname $(realpath $0)); [ -s $1/DESCRIPTIVE.tsv ] || printf 'action\taddress\tsymbol\tbasis\tnote\n' > $1/DESCRIPTIVE.tsv
while IFS= read -r l; do [ -n "$l" ] && { grep -qxF "$l" $1/DESCRIPTIVE.tsv || echo "$l" >> $1/DESCRIPTIVE.tsv; }; done < $D/DESCRIPTIVE.add
python3 - $D $1 <<'PY'
import json, sys, os
D, O = sys.argv[1:3]
b = json.load(open(D + '/_work/base.json')); a = json.load(open(D + '/_work/after.json'))
desc = {l.split('\t')[1]: l.split('\t')[2] for l in open(D + '/DESCRIPTIVE.add') if l.startswith('add\t')}
st = lambda r: (r or {}).get('status', '-')
old = [l.rstrip('\n').split('\t') for l in open(O + '/EXPECTED_MOVES.tsv')][1:] if os.path.exists(O + '/EXPECTED_MOVES.tsv') else []
mv = {}; relab = []
import subprocess, re, csv
MF = {}
try:
    for q in csv.reader(open(os.environ.get('FABLE_ROOT', '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_lf3') + '/rebuild/manifest/functions.tsv'), delimiter='\t'):
        if q and len(q) > 2: MF[q[0].lower()] = (q[1], q[2])
except Exception: pass
def split_top(s):
    out, d, cur = [], 0, ''
    i = 0
    while i < len(s):
        ch = s[i]
        if ch in '<(': d += 1
        elif ch in '>)': d -= 1
        if d == 0 and s.startswith('::', i): out.append(cur); cur = ''; i += 2; continue
        cur += ch; i += 1
    out.append(cur); return out
def relabel(x, sl):
    dn = subprocess.run(['llvm-undname', sl], capture_output=True, text=True).stdout.split('\n')
    if len(dn) < 2 or not sl.startswith('?'): return None
    d = re.sub(r'^(public|private|protected): ', '', dn[1].strip()); d = re.sub(r'^(virtual|static) ', '', d)
    m = re.search(r'(?:__thiscall|__fastcall|__cdecl|__stdcall) (.*)$', d)
    if not m: return None
    q = m.group(1); dep = 0; cut = None
    for i, ch in enumerate(q):
        if ch == '<': dep += 1
        elif ch == '>': dep -= 1
        elif ch == '(' and dep == 0: cut = i; break
    parts = split_top(q[:cut] if cut else q)
    if len(parts) < 2: return None
    cls = '::'.join(parts[:-1]); nm = parts[-1]
    if nm.startswith('~') or nm == parts[-2].split('<')[0]: nm = re.sub(r'<.*', '', nm)
    cls = re.sub(r'\b(class|struct|enum|union) ', '', cls).replace('>>', '> >')
    cur = MF.get(x.lower(), ('', ''))
    return '%s\t%s\t%s\t%s\t%s' % (x, cls, nm, cur[0], cur[1])
for x in set(b) | set(a):
    s0, s1 = st(b.get(x)), st(a.get(x))
    if x in desc and s1 in ('agree_std', 'agree_unverified', 'agree_descriptive') and (a.get(x) or {}).get('self_leaf') == desc[x]: s1 = 'agree_descriptive'
    if s1 == 'catalog_standin':
        # LF22 (main 2026-12-21): a row the kit names whose catalog label is still a stand-in gets a MANIFEST_RELABEL line (module = the
        # self's qualified class, name = its member, as LF21's RELABEL.tsv), and its expected status is the one the record reads without it
        r = a.get(x) or {}; sl = r.get('self_leaf') or ''
        st2 = 'agree_pdb' if sl and sl == r.get('pdb_spelling') else ('agree_descriptive' if desc.get(x) == sl else ('agree_std' if '@std@@' in sl else ''))
        rl = relabel(x, sl) if st2 else None
        if rl: relab.append(rl); s1 = st2
    if s0 != s1: mv[x] = (s0, s1)
with open(O + '/EXPECTED_MOVES.tsv', 'w') as f:
    f.write('address\tfrom\tto\n')
    for x in sorted(mv): f.write('%s\t%s\t%s\n' % (x, mv[x][0], mv[x][1]))
if relab:
    have = set(open(O + '/MANIFEST_RELABEL.tsv').read().splitlines()) if os.path.exists(O + '/MANIFEST_RELABEL.tsv') else set()
    with open(O + '/MANIFEST_RELABEL.tsv', 'a') as f:
        for l in relab:
            if l not in have: f.write(l + '\n')
print('POST_BUILD2: expected moves %d (tool had %d); relabel lines %d' % (len(mv), len(old), len(relab)))
PY
[ -s $D/LOCAL_MODEL_CLEANUP.tsv ] && cp $D/LOCAL_MODEL_CLEANUP.tsv $1/
true
