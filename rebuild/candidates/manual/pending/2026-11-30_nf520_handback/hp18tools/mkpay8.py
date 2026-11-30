#!/usr/bin/env python3
"""mkpay8.py <newsrc dir> <paydir> <addr...>: per row, <paydir>/head/<a>/ = recheck.py's payload + oracle of the landed row (HEAD
text), and <paydir>/new/<a>/ = the same payload with source_cpp = <newsrc>/<a>.cpp and leaf = its `// Leaf:` line (test, flags,
pass pattern unchanged). The oracle holds retail bytes: scratch only, never handed back. Repo root, lane env, python3 -I -B."""
import sys, os, json, re, subprocess, shutil
ns, pd = sys.argv[1:3]; addrs = sys.argv[3:]
for a in addrs:
    h = f'{pd}/head/{a}'; n = f'{pd}/new/{a}'; os.makedirs(h, exist_ok=True); os.makedirs(n, exist_ok=True)
    r = subprocess.run([sys.executable, '-I', '-B', 'tools/decomp_pipeline/linux_lane/lane_tools/recheck.py', h, a], capture_output=True, text=True)
    d = json.load(open(f'{h}/payload.json')); e = d['result']['authored'][0]
    t = open(f'{ns}/{a}.cpp', encoding='utf-8').read(); m = re.search(r'^//\s*Leaf:\s*(\S+)', t, re.M)
    e['source_cpp'] = t
    if m: e['leaf'] = m.group(1)
    json.dump(d, open(f'{n}/payload.json', 'w')); shutil.copy(f'{h}/oracle.tsv', f'{n}/oracle.tsv')
    print(a, 'head_leaf', json.load(open(f'{h}/payload.json'))['result']['authored'][0]['leaf'], 'new_leaf', e['leaf'], 'flags', e.get('flags', []))
