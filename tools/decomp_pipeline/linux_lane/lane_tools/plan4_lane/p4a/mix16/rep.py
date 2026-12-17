#!/usr/bin/env python3
# rep.py ADDR SPEC : apply exact old->new replacements (SPEC: blocks "<<<\nold\n===\nnew\n>>>") to the HEAD row (or new/ copy if present), add NOTE after the Leaf line
import glob, os, re, sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'; NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
a, spec = sys.argv[1:3]
f = glob.glob(f'{W}/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]; n = NEW + '/' + os.path.basename(f)
t = open(n if os.path.exists(n) else f).read()
blocks = re.findall(r'<<<\n(.*?)\n===\n(.*?)\n>>>', open(spec).read(), re.S)
for o, nw in blocks:
    if o == 'NOTE':
        i = t.index('\n', t.index('// Leaf:')) + 1; t = t[:i] + nw + '\n' + t[i:]; continue
    c = t.count(o); assert c == 1, (a, c, o[:80]); t = t.replace(o, nw)
open(n, 'w').write(t); print(a, len(blocks), 'edits')
