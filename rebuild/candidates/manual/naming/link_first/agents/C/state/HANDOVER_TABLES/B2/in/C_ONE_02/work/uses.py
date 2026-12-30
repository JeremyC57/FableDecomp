"""uses.py HEADER [SWITCH..]: the include block of the two shortest landed rows that include engine/HEADER.h (and set the switches)"""
import sys,subprocess,re,os
W=os.environ['W']; h=sys.argv[1]; sw=sys.argv[2:]
F=subprocess.run(['grep','-rlF','engine/%s.h"'%h,W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
L=[]
for f in F:
    t=open(f,encoding='latin1').read()
    if all(re.search(r'#define\s+%s\b'%s,t) for s in sw): L.append((len(re.findall(r'(?m)^#',t)),f,t))
print('==',h,len(L))
for n,f,t in sorted(L)[:1]:
    print(f.split('compiled/')[1]); print('\n'.join(re.sub(r'\s*//.*','',l) for l in t.replace('\r','').split('\n') if re.match(r'\s*#',l)))
