"""testdiff.py [KIT..]: landed kits of C: every test that a landing changed (not added), whether the README names it, and how many checks it had before and has now."""
import re,subprocess,sys
g=lambda *a: subprocess.run(('git',)+a,capture_output=True).stdout.decode('utf-8','replace')
B='rebuild/candidates/manual/naming/link_first/agents/C/kits/'; want=set(sys.argv[1:])
def score(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
    return len(re.findall(r'\b(?:CHECK|EXPECT|ASSERT|REQUIRE|assert|Check|check|expect)\w*\s*\(',t))+len(re.findall(r'\bif\s*\(',t))+len(re.findall(r'==|!=|memcmp|strcmp',t)), '_ROW' in t or 'extern' in t
tot=0
for l in g('log','--since=2026-12-22','--format=%h %s','--grep=LF kit C_').splitlines():
    m=re.match(r'(\w+) land:.*\(LF kit (C_\w+)\)',l)
    if not m or (want and m[2] not in want): continue
    h,k=m.groups(); r=g('show','HEAD:'+B+k+'/README.md').lower()
    for s in g('diff-tree','--no-commit-id','--name-status','-r',h,'--','rebuild/tests').splitlines():
        st,p=s.split('\t')[:2]
        if not p.endswith('_test.cpp') or st!='M': continue
        a=re.search(r'_([0-9a-f]{8})_test',p)[1]; o,n=g('show',h+'^:'+p),g('show',h+':'+p); so,sn=score(o)[0],score(n)[0]; tot+=1
        if want or sn<so: print(k,h,a,'named' if a in r else 'NOT NAMED','checks %d -> %d'%(so,sn),'lines %d -> %d'%(o.count('\n'),n.count('\n')))
print('changed tests',tot)
