"""includers.py KIT [REF]: C's includers.py (RESCUE/CB2/tools) with the row list of in/KIT/rows.txt, read at REF of the shared repository (default: the own tree's base)"""
import sys,re,subprocess
S='SCRATCH'; L=S+'/lanes/CD2/'; K=sys.argv[1]; ref=sys.argv[2] if len(sys.argv)>2 else open(L+'tree/BASE').read().strip()
G=subprocess.run(['git','-C',S+'/wt_gen','grep','-n','src/compiled/',ref,'--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout; inc={}
for l in G.split('\n'):
    m=re.match(r'[^:]+:rebuild/(src/compiled|tests)/\S*_([0-9a-f]{8})(?:_test)?\.cpp:\d+:\s*#\s*include\s*"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',l)
    if m: inc.setdefault(m[3],set()).add((m[2],m[1]))
def outside(rows):
    todo=list(rows); seen={}
    while todo:
        x=todo.pop()
        for a,k in inc.get(x,()):
            if a not in rows and (a,k) not in seen: seen[a,k]=x; k=='src/compiled' and todo.append(a)
    return seen
c=max(inc,key=lambda x:len(inc[x])); print('control: parent',c,'has',len({a for a,_ in outside({c})}),'includers')
rows=set(open(L+f'in/{K}/rows.txt').read().split()); s=outside(rows)
for (a,k),x in sorted(s.items()): print('INCLUDER',a,k,'of',x)
print('INCLUDERS',K,'rows',len(rows),'outside',len({a for a,_ in s}))
