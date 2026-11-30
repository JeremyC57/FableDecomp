#!/usr/bin/env python3
"""mkpair.py <paydir> <addr>=<new_src>[,<new_test>] ...: for each row, <paydir>/head/<a>/ = recheck.py's payload + oracle of the landed
row (HEAD), <paydir>/new/<a>/ = the same payload with source_cpp (and test_cpp if given) replaced. Oracle stays in work/. Repo root."""
import sys, os, json, subprocess, shutil
P = sys.argv[1]
for arg in sys.argv[2:]:
    a, f = arg.split('=', 1); fs = f.split(',')
    h = f'{P}/head/{a}'; n = f'{P}/new/{a}'; os.makedirs(h, exist_ok=True); os.makedirs(n, exist_ok=True)
    r = subprocess.run(['python3', '-I', '-B', 'tools/decomp_pipeline/linux_lane/lane_tools/recheck.py', h, a], capture_output=True, text=True)
    if r.returncode: print('RECHECK_FAIL', a, r.stderr[-300:]); continue
    d = json.load(open(f'{h}/payload.json')); e = d['result']['authored']; assert len(e) == 1 and e[0]['address'] == a, a
    e[0]['source_cpp'] = open(fs[0], encoding='utf-8').read()
    import re; lf = re.search(r'^//\s*Leaf:\s*(\S+)', e[0]['source_cpp'], re.M)
    if lf: e[0]['leaf'] = lf.group(1)
    if len(fs) > 1: e[0]['test_cpp'] = open(fs[1], encoding='utf-8').read()
    json.dump(d, open(f'{n}/payload.json', 'w')); shutil.copy(f'{h}/oracle.tsv', f'{n}/oracle.tsv')
    print(a, e[0].get('leaf'), e[0].get('flags'), 'ok')
