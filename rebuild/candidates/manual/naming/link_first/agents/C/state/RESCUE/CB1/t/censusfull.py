"""censusfull.py [LIST_OUT]: run in a tree (W or cwd's env W): every catalogue row whose source text at HEAD has no entry (address.sha1 of the text) in $CENSUS_CACHE. Prints the count and the first rows, writes the list;
exit 1 when a row is missing (main, 2026-12-27: after a restore the cache was old and the build missed callers without a message), 2 when nothing could be read."""
import os,sys,subprocess as sp,threading,hashlib
sys.path.insert(0,os.environ['L']+'/t'); import lib
c=lib.cat(); W=os.environ['W']; have=set(os.listdir(os.environ['CENSUS_CACHE'])); m=[]; nosrc=[]
P=[(a,'rebuild/src/compiled/'+c[a]['Source']) for a in sorted(c) if c[a].get('Source')]
p=sp.Popen(['git','-C',W,'cat-file','--batch'],stdin=sp.PIPE,stdout=sp.PIPE)
threading.Thread(target=lambda:(p.stdin.write(''.join('HEAD:%s\n'%x for _,x in P).encode()),p.stdin.close())).start()
for a,x in P:
    h=p.stdout.readline().decode().split()
    if not h or h[-1]=='missing': nosrc.append(a); continue
    if '%s.%s.tsv'%(a,hashlib.sha1(p.stdout.read(int(h[2])+1)[:-1]).hexdigest()) not in have: m.append(a)
if len(sys.argv)>1: open(sys.argv[1],'w').write(''.join(a+'\n' for a in m))
print('censusfull: %d rows at HEAD of %s, without a source %d, without a census entry %d %s'%(len(P),W,len(nosrc),len(m),' '.join(m[:8])))
sys.exit(2 if len(P)<50000 else 1 if m or nosrc else 0)
