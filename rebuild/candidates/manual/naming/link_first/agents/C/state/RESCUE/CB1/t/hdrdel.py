"""hdrdel.py KIT...: lines of HEAD's headers that the kit's patch deletes (a stale draft can take back landed text)"""
import os,sys,re
for K in sys.argv[1:]:
    t=open(f"{os.environ['L']}/k/{K}.patch",encoding='latin-1').read()
    for p in re.split(r'(?m)^(?=diff --git )',t):
        m=re.match(r'diff --git a/(rebuild/include/\S+)',p)
        if not m: continue
        d=[l for l in p.split('\n') if l[:1]=='-' and l[:4]!='--- ' and l.strip('- \t\r')]
        a={l[1:].strip() for l in p.split('\n') if l[:1]=='+' }; d=[l for l in d if l[1:].strip() not in a]
        if d: print(K,m[1][16:],len(d)); [print('    '+l[:170]) for l in d]
