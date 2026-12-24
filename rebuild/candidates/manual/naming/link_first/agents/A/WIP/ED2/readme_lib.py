"""readme_lib.py : the numbers of a finished kit build for its README (stops when a check is missing or not clean)"""
import os,re,subprocess
E=os.environ; L=E['L']
def nums(K):
    D=E['KITS']+'/'+K; fin=open(L+'/finish_%s.log'%K).read(); g=lambda r:re.search(r,fin) or exit('missing '+r); st=g(r'strict leaf \+ headers: (\d+) / (\d+)'); assert st[1]==st[2]
    ts=g(r'KIT_TESTS \S+ (\d+) rows, 0 not PASS'); ct=g(r'CALLTARGETS \S+ (\d+) references, 0 BAD, 0 BAD VALUE'); g(r'PKGATE \S+ PASS'); g(r'PRECHECK_PASS'); ol=g(r'OWNLINK \S+: (\d+) owner objects.*?lines=(\d+); HEAD.*?lines=(\d+); gained 0'); orp=g(r'orphans: 0')
    hd=re.search(r'--headers: (\d+) includers of (\d+) headers, (\d+) differ',fin); sd=open(L+'/ho_%s/STRONGDEF.txt'%K).read(); cl=[x for x in sd.splitlines() if x.startswith('CLASH')]; assert not cl,cl[:3]
    n=lambda k:len(re.findall('(?m)^%s\t'%k,sd)); c=open(L+'/kit_%s/copies.md'%K).read().rstrip('\n'); m=re.search(r'\| all \| (\d+) \| (\d+) \| (\d+) \| (\d+)',c); assert 'not wrong at HEAD: []' in c,c[-300:]
    cm=subprocess.run(['git','log','-1','--format=%h'],cwd=E['W'],capture_output=True,text=True).stdout.strip(); rows=open(D+'/rows.txt').read().split()
    chk='''- strict leaf + headers: %s of %s; tests: %s rows, 0 not PASS
- call targets: %s references, 0 bad; orphans: 0
- step 6b: %d pairs equal, 0 clash%s
- owner link (step 7b, run by the editor with the gate's `lnk.py` and `lnk_gained.py`): %s objects, LNK lines %s at HEAD and %s now, nothing gained
'''%(st[1],st[2],ts[1],ct[1],n('SAME'),'; %d HEAD lines are strong definitions that stood there before'%n('HEAD') if n('HEAD') else '',ol[1],ol[3],ol[2])
    if hd: chk+='- %s includers of %s headers were recompiled by `--headers`; %s differ, all of them kit rows or listed in the kit\n'%(hd[1],hd[2],hd[3])
    chk+='- PKGATE PASS; pre-check PASS\n'
    return dict(D=D,commit=cm,rows=rows,checks=chk,copies=c,right=(m[1],m[2]),wrong=(m[3],m[4]))
