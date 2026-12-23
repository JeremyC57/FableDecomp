"""recheck.py USERS_LOG OBJECTS : the flagged files of users.py again: equal in everything but .sxdata, and there the same handler names?"""
import os, sys, struct
sys.path.insert(0, os.environ['W'] + '/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff, N
def norm(p, names):
    s, y = coff(p); drop = {i + 1 for i, x in enumerate(s) if x['name'] == '.debug$S'}
    val = lambda x: [N(y[k]['name']) for k in struct.unpack('<%dI' % (len(x['raw']) // 4), x['raw'])] if names and x['name'] == '.sxdata' else bytes(x['raw'])
    return [(i, x['name'], x['ch'], val(x), [(o, t, N(y[k]['name']), y[k]['sec'], y[k]['value']) for o, k, t in x['rel']]) for i, x in enumerate(s) if i + 1 not in drop], [(N(v['name']), v['sec'], v['value'], v['cls']) for _, v in sorted(y.items()) if v['sec'] not in drop]
bad = n = 0
for l in open(sys.argv[1]):
    if not l.startswith('DIFFERS'): continue
    if 'one tree only' in l: print('ONE TREE ONLY', l.strip()); bad += 1; continue
    b = os.path.basename(l.split()[1])[:-4]; h, k = (sys.argv[2] + '/%s.%s.obj' % (b, x) for x in 'hn'); n += 1
    if norm(h, 1) != norm(k, 1): print('REALLY DIFFERS', l.strip()); bad += 1
print(n, 'flagged;', n - bad, 'for .sxdata only;', bad, 'really different')
