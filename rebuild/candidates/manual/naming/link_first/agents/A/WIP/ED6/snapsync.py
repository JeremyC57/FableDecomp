"""snapsync.py : makes lanes/ED2/snap/rebuild/{src,include,oracles,tests} equal to wt_ed2"""
import os,filecmp,shutil
S=os.environ['S']; n=d=0
for t in('src','include','oracles','tests'):
    a=S+'/wt_ed2/rebuild/'+t; b=S+'/lanes/ED2/snap/rebuild/'+t; A={os.path.relpath(r+'/'+f,a) for r,_,fs in os.walk(a) for f in fs}; B={os.path.relpath(r+'/'+f,b) for r,_,fs in os.walk(b) for f in fs}
    for f in A:
        if f not in B or not filecmp.cmp(a+'/'+f,b+'/'+f,False): os.makedirs(os.path.dirname(b+'/'+f),exist_ok=True); shutil.copyfile(a+'/'+f,b+'/'+f); n+=1
    for f in B-A: os.remove(b+'/'+f); d+=1
print('copied',n,'removed',d)
