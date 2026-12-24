"""ppdiff.py NEWINCLUDE ROW.. (cwd tree): diff of the preprocessed text (equiv_check.py's pp) between rebuild/include and NEWINCLUDE"""
import sys,os,glob,difflib,importlib.util
n=sys.argv[1]; rows=sys.argv[2:]; src=open(os.environ['LT']+'/lane_merge/equiv_check.py').read()
i=src.index('\ndef one('); sys.argv=['x','rebuild/include',n,'/dev/null','/dev/null']; g={}; s=src[:i]; s=s.replace("return hashlib.sha1(","return r.stdout,hashlib.sha1(",1); exec(s,g)
for a in rows:
    for f in glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a):
        o=g['pp']('rebuild/include',f); w=g['pp'](n,f); o,w=[(x[0]) for x in (o,w)]
        print('==',a); 
        if not isinstance(o,str): print(type(o),str(o)[:200]); continue
        print('\n'.join(l[:200] for l in difflib.unified_diff(o.split('\n'),w.split('\n'),lineterm='',n=0))[:2500])
