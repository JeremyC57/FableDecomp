# unlinkpending.py TREE..: undoes linkpending.py: every file under rebuild/candidates/manual/pending with more than one name gets a copy of its own (new file, then rename over it)
import os,sys,shutil
S='SCRATCH/'
for w in sys.argv[1:]:
    n=0
    for d,_,fs in os.walk(S+w+'/rebuild/candidates/manual/pending'):
        for f in fs:
            a=d+'/'+f
            if not os.path.islink(a) and os.lstat(a).st_nlink>1: shutil.copy2(a,a+'.cp~'); os.replace(a+'.cp~',a); n+=1
    print(w,n,'files have their own copy again',flush=True)
