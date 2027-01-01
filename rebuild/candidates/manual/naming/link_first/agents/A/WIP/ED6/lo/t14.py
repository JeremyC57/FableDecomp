import os,re,glob,shutil
p=glob.glob('w/L1m/rebuild/src/compiled/00/7f/*_007fba20.cpp')[0]; t=open(p).read(); D='#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n'; assert D in t
A='#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN\n'; B='#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE\n'
for v,x in (('v1',A),('v2',B),('v3',A+B)):
    shutil.rmtree('w/'+v,ignore_errors=True); q='w/%s/%s'%(v,p[6:]); q='w/'+v+'/'+p.split('/',2)[2]; os.makedirs(os.path.dirname(q)); open(q,'w').write(t.replace(D,D+x)); open('w/%s/rows'%v,'w').write('007fba20\n')
