#!/usr/bin/env python3
"""drectve568.py <head.obj> <new.obj> <renames.tsv>: .drectve tokens of both objects (llvm-readobj --coff-directives); HEAD tokens mapped
through the renames (a /alternatename line's LHS by the rename, its RHS by the same rename with the template-name prefix ??$X@..@ -> ?X);
prints tokens only in HEAD (mapped) / only in new, and EQUAL_UNDER_RENAMES when both are empty."""
import sys, subprocess, re
def toks(o):
    t = subprocess.run(['llvm-readobj', '--coff-directives', o], capture_output=True, text=True).stdout
    m = re.search(r'Directive\(s\):\s*(.*)', t)
    return m.group(1).split() if m else []
ren = {}
for l in open(sys.argv[3]):
    c = l.rstrip('\n').split('\t')
    if len(c) >= 3: ren[c[1]] = c[2]
def nontemplate(s):   # ??$Name@<targs>@Class@@rest -> ?Name@Class@@rest (VC7.1 alternatename RHS form)
    m = re.match(r'\?\?\$(\w+)@(.*)$', s)
    if not m: return None
    name, rest = m.group(1), m.group(2)
    i = rest.find('@@@'); return '?' + name + '@' + rest[i + 3:] if i >= 0 else None
mapr = dict(ren)
for o, n in ren.items():
    a, b = nontemplate(o), nontemplate(n)
    if a and b: mapr[a] = b
def mp(t):
    m = re.match(r'(/alternatename:)([^=]+)=(.*)$', t)
    if m: return m.group(1) + mapr.get(m.group(2), m.group(2)) + '=' + mapr.get(m.group(3), m.group(3))
    return t
H = [mp(t) for t in toks(sys.argv[1])]; N = toks(sys.argv[2])
print('HEAD tokens', len(H), 'new tokens', len(N))
for t in sorted(set(H) - set(N)): print('ONLY_HEAD', t[:220])
for t in sorted(set(N) - set(H)): print('ONLY_NEW', t[:220])
if set(H) == set(N) and len(H) == len(N): print('EQUAL_UNDER_RENAMES')
