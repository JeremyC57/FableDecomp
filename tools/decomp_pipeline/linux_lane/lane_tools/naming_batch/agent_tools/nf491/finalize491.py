#!/usr/bin/env python3
"""finalize491.py <batch>: NF491 finalize (= finalize489) for self-change units (finalize481 + self renames).
Inputs in batches/<b>/: rows.txt, renames.tsv (address, old, new, target: callee renames AND the self rename of a self row),
selfren.tsv (address, old self, new self), route.txt (one-line route text for the reasons), HOLDS.tsv (optional: address <TAB> reason,
manual holds such as a ruling-pending caller), UNITS.tsv_in (optional: address <TAB> unit; default each row its own unit),
TABLE_CHANGES.tsv / HAND_TABLE_CHANGES.tsv (written by hand or by tablefix; kept as they are).
Gates read (work/ and evidence/): vland HEAD / new (work/vland_<b>{h,n}.log, same grade, MATCH / RELOCATION_MATCH, test PASS);
r449d strict (work/strict_<b>{h,n}.log: PASS -> HEADER_POLICY is a hold); objgate (evidence/objgate_summary.tsv ALL_EQ, gate489);
name_gate (evidence/namegate_summary.tsv NO_WORSE, namegate489: the new row against its NEW self); pk (evidence/pk_summary.txt OK);
xrcheck (evidence/xrcheck.txt: every callee rename OK; a row's own self line is checked instead as `graded new self == selfren new`
from the new vland payload); link (evidence/linkverdict.txt PASS).
A unit (UNITS) is ACCEPT only when every row of it passes; otherwise every row of the unit is HOLD (rows move to <b>_hold).
Writes RESULTS.tsv (old / new = HEAD / new self symbol; no `; target`), SELF_SYMBOLS.tsv (five columns; the new self for a self row),
UNITS.tsv, head/payload.json (HEAD payload of the ACCEPT rows; the oracle stays in work/). Releases the locks of HOLD rows."""
import sys, os, re, csv, json, shutil, collections, subprocess, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
LOCK = R + '/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh'
b = sys.argv[1]; B = W + '/batches/' + b; E = B + '/evidence'
def tsv(p): return [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8') if l.strip()] if os.path.exists(p) else []
rows = open(B + '/rows.txt').read().split()
ren = tsv(B + '/renames.tsv'); sren = {r[0]: r for r in tsv(B + '/selfren.tsv')}
route = open(B + '/route.txt').read().strip() if os.path.exists(B + '/route.txt') else 'self retype'
holds = {r[0]: r[1] for r in tsv(B + '/HOLDS.tsv')}
units = {r[0]: r[1] for r in tsv(B + '/UNITS.tsv_in')} or {a: a for a in rows}
def grades(f):
    g = {}
    if not os.path.exists(f): return g
    for l in open(f, errors='replace'):
        m = re.match(r'^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|HEADER_POLICY|DIFFER\S*|COMPILE\S*|SRC_FAIL|TCC_FAIL|LINK\S*|FAIL\S*|NO_\S+)\s+(\S+)', l)
        if m: g.setdefault(m.group(1), (m.group(2), m.group(3)))
    return g
gh, gn = grades(W + '/work/vland_%sh.log' % b), grades(W + '/work/vland_%sn.log' % b)
sh, sn = grades(W + '/work/strict_%sh.log' % b), grades(W + '/work/strict_%sn.log' % b)
og = {l[0]: l[1] for l in tsv(E + '/objgate_summary.tsv')}
ng = {l[0]: (l[-1], l[1], l[2]) for l in tsv(E + '/namegate_summary.tsv')[1:]}
ngc = {l[0]: (l[-1], l[1], l[2]) for l in tsv(E + '/namegate_cat_summary.tsv')[1:]}   # name_gate in work/rscat (CATALOG_CHANGES + SELF_SYMBOLS applied)
for a, v in ngc.items():
    if a in ng and ng[a][0] != 'NO_WORSE' and v[0] == 'NO_WORSE': ng[a] = ('NO_WORSE', v[1], v[2])   # NO_WORSE once the coordinator's catalog / label change lands
pk = {l[0]: l[2] for l in tsv(E + '/pk_summary.txt') if len(l) >= 3}
xr = collections.defaultdict(list)
for l in tsv(E + '/xrcheck.txt'):
    a = l[0]
    if a in sren and len(l) > 2 and l[2].startswith(sren[a][2] + ' ->'): continue   # the row's own self line (checked as the graded leaf below)
    xr[a].append(l[1])
lv = open(E + '/linkverdict.txt').read() if os.path.exists(E + '/linkverdict.txt') else ''
linkok = lv.split('\n')[0].rstrip().endswith('PASS')
pn = json.load(open(W + '/work/p_%sn/payload.json' % b)); leafn = {x['address']: x.get('leaf') for x in pn['result']['authored']}
ss = {l[0]: l for l in tsv(R + '/rebuild/oracles/self_symbols.tsv')}
why = collections.defaultdict(list)
for a in rows:
    h, n = gh.get(a), gn.get(a)
    if not h or not n: why[a].append('vland grade missing (%s / %s)' % (h, n))
    else:
        if h[0] != n[0] or h[1] != n[1]: why[a].append('vland HEAD %s v new %s' % (h, n))
        if not n[0].startswith(('MATCH', 'RELOCATION_MATCH')) or n[1] != 'PASS': why[a].append('new grade %s %s' % n)
    if sh.get(a, ('?',))[0] != 'HEADER_POLICY' and sn.get(a, ('?',))[0] == 'HEADER_POLICY': why[a].append('r449d strict PASS -> HEADER_POLICY (header port)')
    if a not in sh or a not in sn: why[a].append('strict check missing')
    if og.get(a) != 'ALL_EQ': why[a].append('objgate %s' % og.get(a))
    if a not in ng: why[a].append('name_gate not run')
    elif ng[a][0] != 'NO_WORSE': why[a].append('name_gate %s (%s -> %s FAIL lines)' % ng[a])
    if pk.get(a) != 'OK': why[a].append('pk %s' % pk.get(a))
    if any(x != 'OK' for x in xr.get(a, [])) or (not xr.get(a) and any(r[0] == a and r[1] != sren.get(a, [None, None])[1] for r in ren)): why[a].append('xrcheck %s' % xr.get(a))
    if a in sren:
        # the graded symbol: a full mangled leaf must equal the new self; a bare leaf names the function, so the new object must DEFINE
        # the new self and not the old (the only definition under that name; objgate already proved the rest of the DEF set unchanged)
        lf_ = leafn.get(a) or ''
        o_ = glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (W, b, a, a)); defs_ = {x[4:] for x in nf.ext_syms(o_[0]) if x.startswith('DEF ')} if o_ else set()
        if lf_.startswith(('?', '@', '_')):
            pre_ = [x for x in defs_ if x.startswith(lf_)] if (lf_.endswith('@') or sren[a][2].startswith(lf_ + '@')) and lf_ != sren[a][2] else None   # a prefix leaf (`?M@Q@`, or `?M@Q` cut at a scope boundary: NF491)
            if lf_ != sren[a][2] and pre_ != [sren[a][2]]: why[a].append('graded leaf %s != new self %s' % (lf_, sren[a][2]))
        if sren[a][2] not in defs_ or sren[a][1] in defs_: why[a].append('new object does not define exactly the new self (%s)' % sren[a][2])
        named = [x for x in defs_ if lf_ and not lf_.startswith(('?', '@', '_')) and re.match(r'^\?%s@' % re.escape(lf_.split('::')[-1]), x)]
        if named and named != [sren[a][2]]: why[a].append('the bare leaf %s names %s' % (lf_, named))
    if a in holds: why[a].append(holds[a])
    if not linkok: why[a].append('batch /FORCE link verdict not PASS')
bad_units = {units[a] for a in rows if why[a]}
for a in rows:
    if units[a] in bad_units and not why[a]: why[a].append('unit %s held (another row of the unit failed)' % units[a])
acc = [a for a in rows if not why[a]]; hold = [a for a in rows if why[a]]
def selfsym(a, new):
    if a in sren: return sren[a][2] if new else sren[a][1]
    return ss[a][1] if a in ss else ''
def reason(a):
    rr = [r for r in ren if r[0] == a and not (a in sren and r[1] == sren[a][1])]
    parts = ['NF491 %s: %s' % (b, route)]
    if a in sren: parts.append('self %s -> %s (the graded symbol is the new self)' % (sren[a][1], sren[a][2]))
    if rr: parts.append('callee respells %s' % ' | '.join('%s -> %s' % (r[1], r[2]) for r in rr))
    parts.append('vland HEAD %s %s / new %s %s; objgate ALL_EQ under exactly these renames, .drectve equal, COMDAT set unchanged; name_gate NO_WORSE (new row v new self); pk 0 new NEQ; xrcheck OK; r449d strict %s -> %s' % (
        gh[a][0], gh[a][1], gn[a][0], gn[a][1], sh[a][0], sn[a][0]))
    return '; '.join(parts)
hb = B + '_hold'
if hold:
    for d in ('rows', 'orig/rows', 'orig/tests', 'tests'): os.makedirs(hb + '/' + d, exist_ok=True)
    with open(hb + '/RESULTS.tsv', 'w') as o:
        o.write('address\tverdict\told\tnew\treason\n')
        for a in hold: o.write('%s\tHOLD\t%s\t%s\t%s\n' % (a, selfsym(a, False), selfsym(a, True), '; '.join(why[a])))
    for a in hold:
        for d in ('rows/%s.cpp', 'orig/rows/%s.cpp', 'orig/tests/%s_test.cpp', 'tests/%s_test.cpp'):
            if os.path.exists(B + '/' + d % a): shutil.move(B + '/' + d % a, hb + '/' + d % a)
    open(hb + '/rows.txt', 'w').write(''.join(a + '\n' for a in hold))
    open(hb + '/renames.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in ren if r[0] in hold))
    open(hb + '/selfren.tsv', 'w').write(''.join('\t'.join(sren[a]) + '\n' for a in hold if a in sren))
open(B + '/rows.txt', 'w').write(''.join(a + '\n' for a in acc))
open(B + '/renames.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in ren if r[0] in acc))
open(B + '/selfren.tsv', 'w').write(''.join('\t'.join(sren[a]) + '\n' for a in acc if a in sren))
with open(B + '/RESULTS.tsv', 'w') as o:
    o.write('address\tverdict\told\tnew\treason\n')
    for a in acc: o.write('%s\tACCEPT\t%s\t%s\t%s\n' % (a, selfsym(a, False), selfsym(a, True), reason(a)))
with open(B + '/SELF_SYMBOLS.tsv', 'w') as o:
    o.write('address\tsymbol\tstatus\tleaf_given\tcurrent_line\n')
    for a in acc:
        m = re.search(r'^// Leaf:\s*(\S+)', open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read(), re.M)
        o.write('%s\t%s\t%s\t%s\t%s\n' % (a, selfsym(a, True), gn[a][0], m.group(1) if m else '', ' | '.join(ss.get(a, []))))
with open(B + '/UNITS.tsv', 'w') as o:
    o.write('address\tunit\n' + ''.join('%s\t%s\n' % (a, units[a]) for a in acc))
for f in ('TABLE_CHANGES.tsv', 'HAND_TABLE_CHANGES.tsv'):
    if not os.path.exists(B + '/' + f): open(B + '/' + f, 'w').write('action\tsymbol\ttarget\twitness\tnote\n')
os.makedirs(B + '/head', exist_ok=True)
p = json.load(open(W + '/work/p_%sh/payload.json' % b)); p['result']['authored'] = [x for x in p['result']['authored'] if x['address'] in acc]
json.dump(p, open(B + '/head/payload.json', 'w'))
for a in hold: subprocess.run(['bash', LOCK, 'NF491', a, 'release'], capture_output=True)
for a in acc:
    r = subprocess.run(['bash', LOCK, 'NF491', a], capture_output=True, text=True)
    if not r.stdout.startswith('OK'): print('  LOCK_LOST', a, r.stdout.strip())
print(b, 'ACCEPT', len(acc), 'HOLD', len(hold))
for a in hold: print('  HOLD', a, '; '.join(why[a])[:300])
