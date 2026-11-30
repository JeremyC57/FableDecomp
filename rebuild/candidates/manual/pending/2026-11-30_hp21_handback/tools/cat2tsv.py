#!/usr/bin/env python3
"""cat2tsv.py <out.tsv>: rebuild/build_candidates.ps1 -> address module source test (read only)."""
import re, sys
t = open('/home/user/FableDecomp/rebuild/build_candidates.ps1', encoding='utf-8', errors='replace').read()
out = open(sys.argv[1], 'w')
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", t, re.S):
    b = m.group(1); d = dict(re.findall(r"(\w+) = '((?:[^']|'')*)'", b))
    if 'Address' in d: out.write('\t'.join([d['Address'].lower(), d.get('Module',''), d.get('Source',''), d.get('TestSource',''), d.get('CompilerFlags','')]) + '\n')
