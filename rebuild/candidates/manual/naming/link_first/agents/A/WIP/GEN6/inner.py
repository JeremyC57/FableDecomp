# inner.py HEAD_PAIRS CODA_ROWS...: rows whose HEAD object names an address inside CODA (0143bb58+1..a7) or g_SalCaps; census pairs
import json,sys,os,re,glob,collections
P=json.load(open(sys.argv[1]))['pairs']; kit=set(open(sys.argv[2]).read().split()); C=collections.defaultdict(set)
for r,v in P.items():
    if not isinstance(v,list): continue
    for s,t in v:
        try: x=int(t,16)
        except: continue
        if 0x143bb58<x<0x143bc00 or 0x139c988<x<0x139ca38: C[(t,s)].add(r)
for (t,s),rs in sorted(C.items()):
    out=[]
    for r in sorted(rs-kit):
        f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%r); m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(f[0]).read()) if f else None
        out.append(r+('<-'+m[1] if m else ''))
    print(t,s,'kit',len(rs&kit),'others',out)
