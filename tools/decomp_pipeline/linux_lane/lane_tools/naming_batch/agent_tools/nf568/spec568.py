#!/usr/bin/env python3
"""spec568.py <batch>: laymove spec (7 columns) for a same-class batch: every data member of every class/struct the HEAD row text
defines, head class = new class, head field = new field. Written to evidence/layout/spec_all.tsv."""
import sys, os, re
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); B = W + '/batches/' + sys.argv[1]
out = []
for a in open(B + '/rows.txt').read().split():
    hf, nf = B + '/orig/rows/%s.cpp' % a, B + '/rows/%s.cpp' % a
    t = open(hf, encoding='utf-8', errors='replace').read()
    t = re.sub(r'//[^\n]*', '', t)
    for m in re.finditer(r'^\s*(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{', t, re.M):
        cls = m.group(1); i = m.end(); depth = 1; j = i
        while depth and j < len(t):
            if t[j] == '{': depth += 1
            elif t[j] == '}': depth -= 1
            j += 1
        body = t[i:j-1]
        # drop nested braces (inline bodies)
        while True:
            nb = re.sub(r'\{[^{}]*\}', ';', body)
            if nb == body: break
            body = nb
        for st in body.split(';'):
            st = re.sub(r'\b(public|private|protected)\s*:', '', st).strip()
            if not st or '(' in st or st.startswith(('typedef', 'enum', 'friend', 'using', 'static', 'class', 'struct')): continue
            for part in st.split(','):
                fm = re.search(r'(\w+)\s*(?:\[[^\]]*\])*\s*(?::\s*\d+)?\s*$', part.strip())
                if fm and fm.group(1) not in ('const', 'unsigned', 'int', 'char'):
                    out.append('\t'.join([a, hf, cls, fm.group(1), nf, cls, fm.group(1)]))
open(B + '/evidence/layout/spec_all.tsv', 'w').write('\n'.join(out) + '\n')
print(len(out))
