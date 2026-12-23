# localtsv.py KITFOLDER : logs/LOCAL_MODELS.tsv, every class model written in a row of the kit (the reading of coordinator/kit/local_models.py), new or at HEAD, with the shared header of that name. Prints the counts and the new ones.
import sys,re,glob,os,subprocess,importlib.util
W='LANEROOT/p9_b7/wt2'; F=sys.argv[1].rstrip('/'); os.chdir(W)
s=importlib.util.spec_from_file_location('lm',W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py'); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
R=[]
for f in sorted(glob.glob(F+'/stage/rebuild/src/**/*.cpp',recursive=True)):
    rel=os.path.relpath(f,F+'/stage'); a=re.search(r'_([0-9a-f]{8})\.cpp$',rel)[1]
    h=m.models(subprocess.run(['git','show','origin/FullDecomp:'+rel],capture_output=True).stdout.decode('utf-8','replace')); n=m.models(open(f,encoding='utf-8',errors='replace').read())
    for c in sorted(n):
        e=glob.glob('rebuild/include/engine/%s.h'%c)+glob.glob('rebuild/include/engine/*_%s.h'%c); R.append((a,c,'HEAD' if c in h else 'new',e[0][len('rebuild/include/'):] if e else ''))
open(F+'/logs/LOCAL_MODELS.tsv','w').write('address\tclass\tnew_or_HEAD\tshared_header_of_that_name\n'+''.join('\t'.join(r)+'\n' for r in R))
print('LOCAL_MODELS.tsv %d models in %d rows, %d new: %s'%(len(R),len({r[0] for r in R}),sum(r[2]=='new' for r in R),' '.join(r[0]+':'+r[1] for r in R if r[2]=='new')))
if len(sys.argv)>2:
    p=sys.argv[2]+'/README.md'; t=open(p).read(); N=sum(r[2]=='new' for r in R); H=len(R)-N
    if '__LOCALCOUNT__' in t: open(p,'w').write(t.replace('__LOCALCOUNT__','%d models in %d rows, %d at HEAD and %d new'%(len(R),len({r[0] for r in R}),H,N)))
