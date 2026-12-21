# testchk.py KIT : rows whose landed test declares (prototype, no body) the row's old self function name: the test links against the
# row object and would LINK_FAIL after the respell (gate step 4 regrade). Prints the addresses.
import sys, os, re, glob, json, subprocess
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
K = S + '/auto1/kits_in/' + sys.argv[1]
base = json.load(open(os.environ.get('BASEJSON', S + '/p9_lf22/base_ref.json')))
rows = [l.split('\t')[0] for l in open(K + '/KIT.tsv').readlines()[1:]]
for a in rows:
    t = glob.glob(S + '/wt_gen4/rebuild/tests/*/*/*_%s_test.cpp' % a)
    if not t: continue
    old = (base.get(a) or {}).get('self_leaf', '')
    d = subprocess.run(['llvm-undname', old], capture_output=True, text=True).stdout.split('\n')
    d = d[1] if len(d) > 1 and old.startswith('?') else old.lstrip('@_')
    m = re.search(r'([~\w]+)(?:<[^()]*>)?\s*\(', d); n = m.group(1) if m else re.sub(r'@\d+$', '', d)
    txt = open(t[0], errors='replace').read()
    proto = re.search(r'\b%s\s*\([^;{)]*\)\s*(const\s*)?;' % re.escape(n), txt)
    defn = re.search(r'\b%s\s*\([^;{)]*\)\s*(const\s*)?(:[^;{]*)?\{' % re.escape(n), txt)
    if proto and not defn: print(a, n)
