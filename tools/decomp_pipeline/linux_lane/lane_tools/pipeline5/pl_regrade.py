#!/usr/bin/env python3
"""pl_regrade.py OUT ADDR... : the gate's step 4 (land_check.sh `# 4. regrade`) on the worktree as it stands (cwd = the worktree, lane env).
recheck.py --with-includers + vland --recheck-landed, LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1; rows whose HEAD text already
carries a shared-header warning (respell_batch's HDR_AS_HEAD rule, kit/hdr_gate.py) are graded with plain headers, as the gate does.
Prints one JSON line: {"ok": [addr], "bad": {addr: reason}, "n": graded rows (includers too), "secs"}. A row is ok when it and every
includer the regrade pulled in read MATCH / RELOCATION_MATCH + PASS with no swept flag or pragma (`MATCH[...]`)."""
import os, sys, re, json, subprocess, time, shutil
t0 = time.time(); R = os.getcwd(); OUT = os.path.abspath(sys.argv[1]); rows = [a.lower() for a in sys.argv[2:]]
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0, LT + '/coordinator/kit'); sys.path.insert(0, LT + '/naming_batch')
import hdr_gate as HG, census_pairs as CP
shutil.rmtree(OUT, ignore_errors=True); os.makedirs(OUT); env = dict(os.environ, LANDVERIFY_WORK=OUT + '/lv')
ent = CP.catalog(R); cat = HG.catalog(); hah = []
for o in rows:
    p = 'rebuild/src/compiled/' + ent[o]['Source'].replace('\\', '/'); hb = subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True).stdout.decode('utf-8', 'replace')
    if hb and HG.warnings(hb, p, HG.module_of(p, cat)): hah.append(o)
res = {}; auth = {}; err = ''
def run(tag, addrs, strict):
    global err
    if not addrs: return
    d = '%s/%s' % (OUT, tag); os.makedirs(d)
    q = subprocess.run([sys.executable, LT + '/recheck.py', d, '--with-includers'] + addrs, capture_output=True, text=True, env=env)
    if q.returncode: err = 'recheck: ' + (q.stdout + q.stderr)[-200:]; return
    e = dict(env, LANDVERIFY_STRICT_LEAF='1'); 
    if strict: e['LANDVERIFY_STRICT_HEADERS'] = '1'
    try: v = subprocess.run([sys.executable, '-u', LT + '/vland.py', d + '/payload.json', d + '/oracle.tsv', '--recheck-landed'], capture_output=True, text=True, env=e, stdin=subprocess.DEVNULL, timeout=9000)
    except subprocess.TimeoutExpired: err = 'vland timeout'; return
    open(d + '/vland.log', 'w').write(v.stdout + v.stderr)
    for a in json.load(open(d + '/payload.json'))['result']['authored']:
        a = (a.get('address') if isinstance(a, dict) else str(a)).lower().replace('0x', '').zfill(8); auth[a] = tag
    for m in re.finditer(r'(?m)^([0-9a-f]{8}) +(\S+) +(\S+)', v.stdout + v.stderr): res[m.group(1)] = (m.group(2), m.group(3))
run('rs', [a for a in rows if a not in hah], True); run('rp', hah, False)
ok = []; bad = {}
good = lambda a: res.get(a, ('-', '-'))[0] in ('MATCH', 'RELOCATION_MATCH') and res.get(a, ('-', '-'))[1] == 'PASS'
others = [a for a in auth if a not in rows and not good(a)]
for a in rows:
    if err: bad[a] = err
    elif not good(a): bad[a] = 'regrade %s %s' % res.get(a, ('no_line', '-'))
    else: ok.append(a)
if others and len(rows) == 1 and rows[0] in ok: ok = []; bad[rows[0]] = 'includer regrade: ' + ' '.join('%s %s %s' % ((a,) + res.get(a, ('no_line', '-'))) for a in others)
print(json.dumps(dict(ok=ok, bad=bad, err=err, includers_bad={a: res.get(a, ('no_line', '-')) for a in others}, n=len(auth), hdr_as_head=hah, secs=round(time.time() - t0, 1))))
