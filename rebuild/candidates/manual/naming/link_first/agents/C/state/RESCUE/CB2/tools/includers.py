"""includers.py KIT : landed rows outside r/KIT/in.txt whose file or test includes (through rows) a source file of the kit whose text changes: their objects are built from the new text, so they belong in the kit"""
import sys,re,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_coord'; K=S+'/lanes/CB2/r/'+sys.argv[1]; rows=set(open(K+'/in.txt').read().split()); inc={}
G=subprocess.run(['git','-C',W,'grep','-n','src/compiled/','HEAD','--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout
for l in G.split('\n'):
    m=re.match(r'HEAD:rebuild/(src/compiled|tests)/\S*_([0-9a-f]{8})(?:_test)?\.cpp:\d+:\s*#\s*include\s*"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',l)
    if m: inc.setdefault(m[3],set()).add((m[2],m[1]))
todo=list(rows); seen={}; 
while todo:
    x=todo.pop()
    for a,k in inc.get(x,()):
        if a not in rows and (a,k) not in seen: seen[a,k]=x; k=='src/compiled' and todo.append(a)
for (a,k),x in sorted(seen.items()): print('INCLUDER',a,k,'of',x)
print('INCLUDERS',sys.argv[1],'rows',len(rows),'outside',len({a for a,_ in seen}))
