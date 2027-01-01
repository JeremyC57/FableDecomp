"""holders.py NAMEPART LEN : lp5 objects holding that copy (older object set: candidates only, compile at HEAD before use)"""
import glob,os,sys
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); A=sys.argv[1:]; sys.argv=['x']; exec(src[:src.index('\nimport re')])
import collections; C=collections.defaultdict(list); k=A[0].encode()
for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj'):
    b=open(p,'rb').read()
    if k not in b: continue
    try: F=funcs(p)
    except Exception: continue
    for n,(sel,c,R) in F.items():
        if A[0] in n: C[len(c),n[:80],sel].append(p[-12:-4])
for q,v in sorted(C.items()): print(q,len(v),v[:12])
