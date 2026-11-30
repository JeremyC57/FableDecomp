#!/usr/bin/env python3
"""objeq520.py <a.obj> <b.obj>: symbols (name, section number, value, storage class), relocations per section, and a sha1 of every
non-debug section's raw data, compared; prints EQUAL / DIFF lines only (no bytes)."""
import sys, subprocess, re, hashlib, json
def rd(o):
    j = json.loads(subprocess.run(['llvm-readobj', '--elf-output-style=JSON', '--sections', '--section-data', '--relocations', '--symbols', o],
                                  capture_output=True, text=True).stdout or 'null')
    return j
def info(o):
    t = subprocess.run(['llvm-readobj', '--sections', '--section-data', '--relocations', '--symbols', o], capture_output=True, text=True).stdout
    secs = {}; cur = None; data = []
    for blk in re.split(r'\n  Section \{', t.split('Relocations [')[0])[1:]:
        nm = re.search(r'Name: (\S+)', blk).group(1); num = re.search(r'Number: (\d+)', blk).group(1)
        d = ''.join(re.findall(r'\(\d+\): ([0-9A-F ]+)', blk)) if 'SectionData' in blk else ''
        secs[num] = (nm, hashlib.sha1(d.replace(' ', '').encode()).hexdigest())
    rel = t.split('Relocations [')[1].split('Symbols [')[0] if 'Relocations [' in t else ''
    syms = re.findall(r'Name: (\S+)\n\s+Value: (\S+)\n\s+Section: (\S+) \((\S+)\)\n\s+BaseType: \S+.*?\n\s+ComplexType: \S+.*?\n\s+StorageClass: (\S+)', t)
    return secs, rel, sorted(set(syms))
a, b = info(sys.argv[1]), info(sys.argv[2])
sa = {k: v for k, v in a[0].items() if not v[0].startswith('.debug')}; sb = {k: v for k, v in b[0].items() if not v[0].startswith('.debug')}
print('SECTIONS', 'EQUAL' if sa == sb else 'DIFF', len(sa), len(sb))
print('RELOCATIONS', 'EQUAL' if a[1] == b[1] else 'DIFF')
print('SYMBOLS', 'EQUAL' if a[2] == b[2] else 'DIFF', len(a[2]), len(b[2]))
if a[2] != b[2]:
    for s in sorted(set(a[2]) ^ set(b[2]))[:20]: print('  sym', '<' if s in a[2] else '>', s)
