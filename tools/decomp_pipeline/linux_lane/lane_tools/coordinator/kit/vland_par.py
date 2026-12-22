#!/usr/bin/env python3
"""vland_par.py PAYLOAD ORACLE [vland flags]: gate step 4's `vland.py PAYLOAD ORACLE --recheck-landed` with the rows split over GATE_JOBS (default 3)
processes. Every process runs the unchanged vland.py on its own share of the payload; a row's work folder is named by its address, so all entries of
one address stay in one share. The outputs are printed one after the other. A share that dies prints fewer PASS lines, and the gate, which counts
PASS lines against the rows of the whole payload, stops. The exit status is the first non-zero one."""
import json, os, subprocess, sys
pay, orc, flags = sys.argv[1], sys.argv[2], sys.argv[3:]
here = os.path.dirname(os.path.abspath(__file__)); vland = os.path.join(here, '..', '..', 'vland.py')
data = json.load(open(pay, encoding='utf-8')); rows = data['result']['authored']; jobs = max(1, int(os.environ.get('GATE_JOBS', '3')))
adr = list(dict.fromkeys(r['address'].lower().replace('0x', '') for r in rows)); share = {a: i % jobs for i, a in enumerate(adr)}
run = []
for k in range(min(jobs, len(adr)) or 1):
    p = '%s.part%d.json' % (pay, k); d = dict(data); d['result'] = dict(data['result'])
    d['result']['authored'] = [r for r in rows if share[r['address'].lower().replace('0x', '')] == k]
    json.dump(d, open(p, 'w', encoding='utf-8')); f = open(p + '.log', 'w+', encoding='utf-8', errors='replace')
    run.append((subprocess.Popen([sys.executable, '-u', vland, p, orc] + flags, stdout=f, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL), f, p))
rc = 0
for q, f, p in run:
    q.wait(); rc = rc or q.returncode; f.seek(0); sys.stdout.write(f.read()); f.close(); os.remove(p); os.remove(p + '.log')
sys.exit(rc)
