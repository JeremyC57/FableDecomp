"""sample.py N SEED : links the tests of N random rows per class ALONE, as verify_and_land.behaviour_of does first. alone = the row's object is never used"""
import sys,os,random,collections,shutil; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path
V.use_toolset(''); e=V.env(); w=Path(os.environ['L']+'/w/sample'); w.mkdir(parents=True,exist_ok=True); R=[l.rstrip('\n').split('\t') for l in open(os.environ['L']+'/modeltests/tests_by_kind.tsv')][1:]; random.seed(int(A[1])); n=collections.Counter(); out=open(os.environ['KEEP']+'/modeltests/sample_%s.tsv'%A[1],'w')
for k in ('MODEL','COPY','OBJECT','INCLUDE'):
    for a,c,t in random.sample([r for r in R if r[1]==k],int(A[0])):
        o=w/'t.obj'; x=w/'t.exe'; s=w/'t.cpp'; [f.unlink(missing_ok=True) for f in (o,x)]; s.write_bytes(open(W+'rebuild/tests/'+t,'rb').read())
        V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%o,str(s)],e)
        if not o.exists(): r='no compile'
        else:
            V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%x,str(o)],V.toolset_env(e)); r='alone' if x.exists() else 'needs object'
        n[k,r]+=1; out.write('\t'.join((a,k,r))+'\n'); out.flush()
print(dict(n))
