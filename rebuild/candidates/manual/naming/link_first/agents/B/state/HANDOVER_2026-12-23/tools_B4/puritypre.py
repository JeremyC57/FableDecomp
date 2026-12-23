"""puritypre.py KDIR.. : the grade rule of the gate's step 4 (crawl/purity.py) on the kit's sources, HEAD against new, before a build"""
import sys,glob,os
B='LANEROOT/p9_b4/'; sys.path[:0]=[B+'w2/tools/decomp_pipeline',B+'w2/tools/decomp_pipeline/crawl']; os.chdir(B+'w2')
import purity
for k in sys.argv[1:]:
    n=0
    for l in open(B+k+'/srcs.txt'):
        a,rel,p=l.rstrip('\n').split('\t')[:3]; t=open(p,errors='replace').read(); h=B+'xh/rebuild/src/compiled/'+rel; c=purity.classify(t); d=purity.classify(open(h,errors='replace').read()) if os.path.exists(h) else 'new'; n+=1
        if not purity.is_genuine(t) or c!=d: print(k,a,'STOP' if not purity.is_genuine(t) else 'LOOK','HEAD',d,'now',c)
    print('purity',k,n)
