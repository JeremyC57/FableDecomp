"""includers.py ROWFILE... : (from CB2) landed rows outside the list whose file or test includes, also through rows, a source of the list. ROWFILE = file with addresses, or a kit folder with stage/."""
import sys,re,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_coord'; inc={}
G=subprocess.run(['git','-C',W,'grep','-n','src/compiled/','HEAD','--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout
for l in G.split('\n'):
    m=re.match(r'HEAD:rebuild/(src/compiled|tests)/\S*_([0-9a-f]{8})(?:_test)?\.cpp:\d+:\s*#\s*include\s*"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',l)
    if m: inc.setdefault(m[3],set()).add((m[2],m[1]))
print('includes read',sum(map(len,inc.values())))
for p in sys.argv[1:]:
    if os.path.isdir(p): rows={m[1] for r,_,f in os.walk(p+'/stage/rebuild/src/compiled') for x in f for m in [re.search(r'_([0-9a-f]{8})\.cpp$',x)] if m}
    else: rows=set(re.findall(r'\b[0-9a-f]{8}\b',open(p).read()))
    todo=list(rows); seen={}
    while todo:
        x=todo.pop()
        for a,k in inc.get(x,()):
            if a not in rows and (a,k) not in seen:
                seen[a,k]=x
                if k=='src/compiled': todo.append(a)
    for (a,k),x in sorted(seen.items()): print('  INCLUDER',a,k,'of',x)
    print(os.path.basename(p.rstrip('/').replace('/in.txt','')),'rows',len(rows),'outside',len({a for a,_ in seen}))
