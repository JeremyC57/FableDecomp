#!/usr/bin/env python3
"""cmtstale.py FILE.. : comment lines that a kit itself makes wrong (no header exists, local model, no name evidence, made-up names). Read each hit."""
import re,sys
PAT=re.compile(r'(?i)\bno (engine|shared) header|local model|modelled (locally|here)|declared here|partial view|no pdb (layout|name)|insufficient naming|link-only|made.up|is a pre-existing stand-in|names? (is|are) descriptive|descriptive placeholder|no header|not in (any|the) pdb|class unknown|unproven|unknown class|\bCClass_|\bvfunc_?\d|\bVirtual\d+|\bC[A-Z]\w*_00[0-9a-f]{6}\b|\b[A-Z]\w+_00[0-9a-f]{6}\b|\bT\* |row-local')
n=0
for f in sys.argv[1:]:
    for i,l in enumerate(open(f,errors='replace'),1):
        p=l.find('//')
        if p<0 or re.search(r'// (Plan phase|TU: thin row)',l): continue
        c=l[p:]
        m=PAT.search(c)
        if m: n+=1; print('%s:%d: [%s] %s'%(f.split('/')[-1][-13:],i,m.group(0),c.strip()[:230]))
print('cmtstale: %d comment lines to read'%n)
