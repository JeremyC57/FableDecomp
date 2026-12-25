"""testinc.py NAME.. (cwd = HEAD tree): landed tests of rows OUTSIDE the kit ($L/NAME_all.txt or r/KIT/in.txt) that include a source file or a test which the kit changes ($L/NAME.patch); such a test can break when a row becomes a thin row. The include gate wants every listed row in the kit when the kit replaces the file"""
import sys,re,os,subprocess
L=os.environ.get('L') or '/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2'
g=subprocess.run(['git','grep','-E',r'include "\.\./(src/compiled|tests)/','--','rebuild/tests'],capture_output=True,text=True).stdout
I={}
for l in g.split('\n'):
    m=re.match(r'(\S+?):.*"\.\./((?:src/compiled|tests)/[^"]+)"',l)
    if m: I.setdefault('rebuild/'+m[2],set()).add(m[1])
for n in sys.argv[1:]:
    A=set(re.findall(r'\b[0-9a-f]{8}\b',open(L+'/%s_all.txt'%n).read())); F=set(re.findall(r'^--- a/(\S+)',open(L+'/%s.patch'%n).read(),re.M)); T={}; todo=set(F)
    while todo:
        f=todo.pop()
        for t in I.get(f,()):
            if t not in T: T[t]=f; todo.add(t)
    o=[t for t in T if not any(a in t for a in A)]
    print('==',n,len(A),'rows',len(F),'files, outside tests',len(o)); [print('  ',t,'<-',T[t].split('/')[-1]) for t in sorted(o)]
