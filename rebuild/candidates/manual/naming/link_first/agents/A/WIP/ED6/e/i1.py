"""i1.py : reworked 06A (no new local classes): the 24 texts and the changed headers of w/lm -> master w/06"""
import glob,os,shutil,filecmp
W=os.environ['W']; n=h=0
for s in glob.glob('w/lm/rebuild/src/compiled/*/*/*.cpp'):
    d=s.replace('w/lm','w/06'); assert os.path.exists(d) or os.path.exists(s.replace('w/lm',W)),d; os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copyfile(s,d); n+=1
for s in glob.glob('w/lm/rebuild/include/**/*.h',recursive=True):
    r=s.replace('w/lm',W); d=s.replace('w/lm','w/06')
    if not os.path.exists(r) or not filecmp.cmp(r,s,False): os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copyfile(s,d); h+=1; print(d)
print(n,'rows',h,'headers')
