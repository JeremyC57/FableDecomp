"""inclcheck.py FOLDER...: a trial folder v12/NAME must compile the draft's text of a row file that another row file includes ("../src/compiled/..."), never HEAD's.
For every such include (followed through all levels) whose address has a file in FOLDER/src, FOLDER/src/compiled/<path> must exist and be that file. Exit 1 with STOP lines otherwise."""
import os,re,sys
L=os.environ['L']; bad=0
for D in sys.argv[1:]:
    D=D if D.startswith('/') else L+'/v12/'+D; n=0; W=os.environ['S']+'/wt_coord/rebuild/src/compiled/'
    mine={f[:-4]:os.path.realpath(D+'/src/'+f) for f in os.listdir(D+'/src') if re.match(r'[0-9a-f]{8}\.cpp$',f)}
    for a,p in sorted(mine.items()):
        todo=[p]; seen=set()
        while todo:
            q=todo.pop()
            if q in seen: continue
            seen.add(q); t=open(q,encoding='latin-1').read()
            for x in re.findall(r'(?m)^\s*#\s*include\s*"(?:\.\./)*(?:src/)?compiled/([^"]+\.cpp)"',t):
                b=re.search(r'_([0-9a-f]{8})\.cpp$',x); b=b and b[1]; c=D+'/src/compiled/'+x
                if b in mine:
                    n+=1
                    if not os.path.exists(c): bad+=1; print('STOP',os.path.basename(D),a,'includes',x,': the draft has',b,'but src/compiled leads to HEAD')
                    elif os.path.realpath(c)!=mine[b]: bad+=1; print('STOP',os.path.basename(D),a,'includes',x,'->',os.path.realpath(c)[-70:])
                    todo.append(mine[b])
                elif os.path.exists(c): todo.append(os.path.realpath(c))
                elif os.path.exists(W+x): todo.append(W+x)
    print(os.path.basename(D),'rows',len(mine),'includes of draft files',n)
sys.exit(bad>0)
