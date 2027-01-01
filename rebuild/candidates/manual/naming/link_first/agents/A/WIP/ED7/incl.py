"""incl.py ROW.. : landed rows whose source includes the file of the given rows (transitively)"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
I=collections.defaultdict(set)
for l in subprocess.run(['grep','-rHE','^[ \t]*#[ \t]*include[ \t]+"[^"]*src/compiled/','rebuild/src/compiled'],cwd=W,capture_output=True,text=True).stdout.splitlines():
    f,x=l.split(':',1); m=re.search(r'src/compiled/([^"]+)"',x); I[os.path.basename(m[1])].add(f)
def go(a,seen):
    for f in I.get(os.path.basename(C()[a]['Source']),()):
        b=f[-12:-4]
        if b not in seen: seen.add(b); go(b,seen)
    return seen
if __name__=='__main__':
    for a in sys.argv[1:]: print(a,*sorted(go(a,set())))
