"""testclaim.py KITDIR: addresses that the README names in a sentence about new, changed or rewritten tests, but for which FILES.tsv has no _test.cpp line (a hint to read, not a verdict)."""
import re,sys,os
k=sys.argv[1]; files={m.lower() for m in re.findall(r'_([0-9a-fA-F]{8})_test\.cpp',open(k+'/FILES.tsv',errors='replace').read())}
t=re.sub(r'`[^`\n]*`','',open(k+'/README.md',encoding='utf-8',errors='replace').read()); miss={}
for s in re.split(r'(?<=[.:])\s+|\n',t):
    if re.search(r'\btests?\b',s,re.I) and re.search(r'\bnew\b|written again|rewritten|chang|follow|\btests? of 0x|\btests? of the row',s,re.I) and not re.search(r'\bno test|not? .{0,20}test|unchanged|not changed|stays? as|keeps? ',s,re.I):
        a=[x.lower() for x in re.findall(r'0x([0-9A-Fa-f]{8})',s)]; b=[x for x in a if x not in files]
        if b: miss[s.strip()[:150]]=b
print('test files in the kit:',len(files),'; sentences about tests with addresses that have none:',len(miss))
for s,b in miss.items(): print('  ',' '.join(b[:14]),'|',s)
