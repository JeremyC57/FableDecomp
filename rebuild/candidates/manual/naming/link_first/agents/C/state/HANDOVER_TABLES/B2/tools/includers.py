"""includers.py KITFOLDER [REV]: landed rows and tests outside the kit whose file takes in (also through rows) a source of the kit whose text changes."""
import sys,re,glob,subprocess
K=sys.argv[1]; R=sys.argv[2] if len(sys.argv)>2 else 'origin/FullDecomp-C'
kit={f[-12:-4] for f in glob.glob(K+'/stage/rebuild/src/compiled/*/*/*.cpp')}; rows=kit|set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(K+'/rows.txt').read())); inc={}
G=subprocess.run(['git','grep','-n','src/compiled/',R,'--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout
for l in G.split('\n'):
    m=re.search(r'rebuild/(src/compiled|tests)/\S*_([0-9a-f]{8})(?:_test)?\.cpp:\d+:\s*#\s*include\s*"[^"]*src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',l)
    if m: inc.setdefault(m[3],set()).add((m[2],m[1]))
todo=list(kit); seen={}
while todo:
    x=todo.pop()
    for a,k in inc.get(x,()):
        if a not in rows and (a,k) not in seen:
            seen[a,k]=x
            if k!='tests': todo.append(a)
for (a,k),x in sorted(seen.items()): print('INCLUDER',a,k,'of',x)
print('includers outside',len(seen),'of',len(kit),'changed sources')
