"""patches.py: proven/<row>.cpp -> patches/<group>.patch (unified diff against the row file, bytes kept: CRLF, encoding). Leading defines go below the header
comment; a text moved this way is compiled again (obj/moved) and every function must equal obj/final. Then every patch is tried with `git apply --check` on the main tree (reads only)."""
import sys,difflib,subprocess; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import final
from collections import Counter,defaultdict
P=final.plan(); FR={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(ME+'/tmp/final.tsv')}; IX=[]; K=Counter(); D=defaultdict(list)
for h in('00e54c50','00cdbf10'): P[h]={'HOME_NAME':[]}
os.makedirs(ME+'/patches',exist_ok=True)
for a in sorted(P):
    raw=open(spath(a),'rb').read(); crlf=raw.count(b'\r\n')>raw.count(b'\n')/2; K['crlf' if crlf else 'lf']+=1
    try: raw.decode('utf-8'); enc='utf-8'
    except UnicodeDecodeError: enc='latin1'; K['not utf-8']+=1
    n=open(f'{ME}/proven/{a}.cpp',encoding='utf-8').read(); L=n.split('\n'); i=0
    while L[i].startswith('#define'): i+=1
    if i and L[i].startswith('//'):
        j=i
        while L[j].startswith('//'): j+=1
        L=L[i:j]+L[:i]+L[j:]; n='\n'.join(L); r=build(a,'moved',src=n,overlay=ME+'/hdrc',force=True); K['moved']+=1
        if r: print(a,'MOVED FAILS',r[-200:]); continue
        x,y=funcs(opath(a,'moved')),funcs(opath(a,'final')); 
        if set(x)!=set(y) or any(verdict(x[m],y[m])!='EQ' for m in x): print(a,'MOVED DIFFERS'); continue
        open(f'{ME}/proven/{a}.cpp','w',encoding='utf-8').write(n)
    if enc!='utf-8': print(a,'encoding'); 
    if '\ufffd' in n: print(a,'replacement characters')
    e=raw.decode(enc).replace('\r\n','\n'); n2=n.rstrip('\n')+e[len(e.rstrip('\n')):]
    if n2!=n: n=n2; open(f'{ME}/proven/{a}.cpp','w',encoding='utf-8',newline='').write(n); K['line end restored']+=1
    new=n.encode(enc); new=new.replace(b'\n',b'\r\n') if crlf else new
    f='rebuild/src/compiled/'+CAT[a][0]; o=[l+b'\n' for l in raw.split(b'\n')]; w=[l+b'\n' for l in new.split(b'\n')]
    o[-1]=o[-1][:-1]; w[-1]=w[-1][:-1]; o=[l for l in o if l]; w=[l for l in w if l]; out=[]
    for l in difflib.diff_bytes(difflib.unified_diff,o,w,b'a/'+f.encode(),b'b/'+f.encode()): out.append(l if l.endswith(b'\n') else l+b'\n\\ No newline at end of file\n')
    g=next(iter(P[a])) if a in FR or 'HOME_NAME' in P[a] else '?'; g='undecided/'+g if FR.get(a,['',''])[1]=='STILL' else g; D[g].append(b''.join(out)); IX.append(f'{a}\tpatches/{g}.patch\t'+' '.join(P[a]))
for h in('CQ_OakValeBanditRaidScript','CQ_TraderConflictEvilScript','CV_MazeResearchScript'):
    f='rebuild/include/engine/'+h+'.h'; o=open(ROOT+'/'+f,'rb').read(); w=open(f'{ME}/hdrc/engine/{h}.h').read().encode(); w=w.replace(b'\n',b'\r\n') if b'\r\n' in o else w
    D['HEADERS'].append(b''.join(difflib.diff_bytes(difflib.unified_diff,o.splitlines(True),w.splitlines(True),b'a/'+f.encode(),b'b/'+f.encode())))
for g in D:
    p=f'{ME}/patches/{g}.patch'; open(p,'wb').write(b''.join(D[g])); r=subprocess.run(['git','-C','/home/user/FableDecomp','apply','--check',p],capture_output=True,text=True); K['check ok' if not r.returncode else 'check BAD']+=1
    print(g,len(D[g]),'ok' if not r.returncode else r.stderr[:300])
print(dict(K))
open(ME+'/patches/INDEX.tsv','w').write('row\tpatch\tgroups\n'+'\n'.join(IX)+'\n')
