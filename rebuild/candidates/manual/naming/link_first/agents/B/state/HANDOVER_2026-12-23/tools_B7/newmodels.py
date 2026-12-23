# newmodels.py K.. : classes that each prepared source models anew against origin/FullDecomp (the reading of local_models.py, before a build)
import re,sys,glob,os,subprocess
B='LANEROOT/p9_b7/'; W=B+'wt2'; P=re.compile(r"(?:^|[^A-Za-z0-9_<,])(?:struct|class) +([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^:{;][^{;]*)?\{", re.M)
m=lambda t:set(P.findall(re.sub(r'//.*','',t)))
for k in sys.argv[1:]:
    seen={}
    for a in open(B+k+'/A.txt').read().split():
        p=B+k+'/p/%s.cpp'%a; f=glob.glob(B+'hw/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(B)+3:]
        h=subprocess.run(['git','-C',W,'show','origin/FullDecomp:'+f],capture_output=True).stdout.decode('utf-8','replace')
        for c in sorted(m(open(p,errors='replace').read())-m(h)):
            seen.setdefault(c,[]).append(a); print(k,a,c,'STOP' if glob.glob(B+'hw/rebuild/include/engine/'+c+'.h')+glob.glob(B+'hw/rebuild/include/engine/*_'+c+'.h') else 'REVIEW')
    for c,x in seen.items():
        if len(x)>1: print(k,'STOP',c,'is modelled anew in',len(x),'files',*x)   # local_models.py STOP: one class in two or more files
