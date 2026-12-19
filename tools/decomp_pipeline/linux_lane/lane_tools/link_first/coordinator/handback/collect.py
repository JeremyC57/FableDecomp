#!/usr/bin/env python3
"""collect.py AGENT SRC_DIR KIND [subpath...]: copy text work of an agent into the handback tree.
KIND: state (top-level notes of SRC_DIR), tools (whole dir), wip (source dirs).
Filters: text extensions only, no logs/obj/bins, no _work/sbx/oldinc/gate/w dirs, files <= 400 KB."""
import os, sys, shutil, re
H = '$S/handback/repo'
agent, src, kind = sys.argv[1], sys.argv[2], sys.argv[3]; subs = sys.argv[4:] or ['.']
EXT = {'.patch', '.diff', '.cpp', '.h', '.hpp', '.c', '.py', '.sh', '.tsv', '.md', '.java'}
SKIPD = {'_work', 'sbx', 'oldinc', 'gate', 'w', 'obj', 'logs', 'stage_obj', '__pycache__', 'out', 'build', 'tmp'}
TXT_OK = re.compile(r'(STATE|TOOLS|NOTES|README|HOLD|holds|list|plan|PLAN|todo|TODO)', re.I)
dest = {'state': H + '/rebuild/candidates/manual/naming/link_first/agents/state/' + agent,
        'tools': H + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/agent_tools/' + agent,
        'wip': H + '/rebuild/candidates/manual/wip/2026-12-19/' + agent}[kind]
n = skipped = 0
def ok(p, name):
    e = os.path.splitext(name)[1]
    if os.path.getsize(p) > 400 * 1024: return False
    if e in EXT: return True
    if e == '.txt' and TXT_OK.search(name): return True
    if name in ('env.sh',) : return True
    return False
for s in subs:
    base = os.path.join(src, s)
    if os.path.isfile(base):
        if ok(base, os.path.basename(base)):
            os.makedirs(dest, exist_ok=True); shutil.copy2(base, os.path.join(dest, os.path.basename(base))); n += 1
        else: skipped += 1
        continue
    top = kind == 'state'
    for root, dirs, files in os.walk(base):
        dirs[:] = [] if top else [d for d in dirs if d not in SKIPD and not os.path.islink(os.path.join(root, d))]
        for f in files:
            p = os.path.join(root, f)
            if os.path.islink(p): continue
            if ok(p, f):
                rel = os.path.relpath(p, src); q = os.path.join(dest, rel); os.makedirs(os.path.dirname(q), exist_ok=True); shutil.copy2(p, q); n += 1
            else: skipped += 1
print(agent, kind, 'copied', n, 'skipped', skipped, '->', dest)
