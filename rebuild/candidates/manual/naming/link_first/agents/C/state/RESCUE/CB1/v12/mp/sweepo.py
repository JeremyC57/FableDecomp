import re,os,sys,subprocess,itertools,random
src=open('u3.cpp').read()
D=re.findall(r'^#define FABLE_\w+$',src,re.M); I=re.findall(r'^#include .*$',src,re.M); T=src[src.index('using namespace NUISystem;'):]
X=['#include "engine/CThingFilter_HasTCOfLeafType.h"','#include "engine/CTCDRegionExit.h"','#include "engine/CTCActionUseScriptedHook.h"']
base=[x for x in I if x not in X]
def t(tag,inc):
    open('s.cpp','w').write('\n'.join(D+inc)+'\n'+T); r=subprocess.run([sys.executable,'run.py','s.cpp'],capture_output=True,text=True).stdout
    print(tag,re.findall(r"\('(\w+ ?a?t? ?\w*)', (\d+)\)",r) or r[:200],flush=True)
for k in range(0,len(base)+1,4): t('at %d'%k,base[:k]+X+base[k:])
random.seed(1)
for i in range(8):
    a=base[:]; 
    for x in X: a.insert(random.randrange(12,len(a)+1),x)
    t('rnd %d'%i,a)
