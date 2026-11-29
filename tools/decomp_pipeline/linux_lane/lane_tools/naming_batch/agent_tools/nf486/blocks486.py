#!/usr/bin/env python3
"""blocks486.py <header.h> ...: for each engine header, the distinct opt-in define sets landed includers use before `#include "engine/<h>"`
(the `#define FABLE_*` lines above the include in rebuild/src/compiled/**). Adds blocks.json entries `<h>|<sorted macros>` = [witness, lines]
(lines = the defines + the include) and prints per header: count of includers per define set."""
import sys, os, re, json, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
bj = A + '/work/blocks.json'; blocks = json.load(open(bj))
srcs = glob.glob(R + '/rebuild/src/compiled/**/*.cpp', recursive=True)
txt = {}
for h in sys.argv[1:]:
    inc = '#include "engine/%s"' % h; sets = collections.Counter(); wit = {}
    for f in srcs:
        if f not in txt:
            try: txt[f] = open(f, encoding='utf-8', errors='replace').read()
            except Exception: txt[f] = ''
        t = txt[f]; i = t.find(inc)
        if i < 0: continue
        pre = t[:i]
        defs = sorted(set(m for m in re.findall(r'^\s*#define\s+(FABLE_\w+)\s*$', pre, re.M)))
        k = '%s|%s' % (h, ','.join(defs)); sets[k] += 1
        wit.setdefault(k, os.path.relpath(f, R + '/rebuild/src/compiled'))
    for k, n in sets.most_common():
        defs = [d for d in k.split('|')[1].split(',') if d]
        if k not in blocks: blocks[k] = [wit[k], ['#define %s' % d for d in defs] + [inc]]
        print('%s\t%d\t%s' % (h, n, k.split('|')[1][:200]))
json.dump(blocks, open(bj, 'w'), indent=0)
