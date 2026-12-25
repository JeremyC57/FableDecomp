# dtread.py OBJDIR ROW:CLASS ...: slot 0 of the class's retail table (vtgate2) and what Fable.exe's deleting destructor there calls
import os,sys,re,subprocess
exec(open(os.environ['L']+'/tools/exedis.py').read().split('\nfor ')[0]) if 0 else None
L=os.environ['L'];LT=os.environ['LT']
for x in sys.argv[2:]:
    r,c=x.split(':'); o=subprocess.run(['python3',LT+'/coordinator/vtgate2.py',f'{sys.argv[1]}/{r}.obj'],capture_output=True,text=True).stdout
    m=re.search(r' 0 \w+ (\w{8}) \?\?_E'+c+'@@',o)
    if not m: print(r,c,'?',o[:200]); continue
    d=subprocess.run(['python3',L+'/tools/exedis.py',m[1],'96'],capture_output=True,text=True).stdout.splitlines(); q=[]
    for l in d:
        if 'call ' in l or 'dword ptr [esi], 0x1' in l: q.append(l.strip()[-60:])
        if ' ret' in l: break
    print(r,c,m[1],q)
