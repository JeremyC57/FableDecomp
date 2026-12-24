import os,pickle,glob,collections,sys
R=os.environ['S']+'/research/RS2/work/'; c=collections.Counter()
for p in sorted(glob.glob(R+'fix2/*.pkl')):
    z=pickle.load(open(p,'rb')); print(os.path.basename(p)[:8],'OK' if z['ok'] else 'NO',(z['why'] or '')[:200],'|',';'.join(z['notes'])[:140],z.get('mode','')); c[z['ok']]+=1
print(c)
