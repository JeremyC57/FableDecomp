# ownsame.py HEADOBJ SRC SUBSTR...: compile SRC, own function (name contains SUBSTR) against HEAD's object: raw bytes and relocation places
import sys,os,subprocess
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
h,s,n=sys.argv[1:4]; o=os.environ['L']+'/nv/hn/own_'+os.path.basename(s)+'.obj'
if os.path.exists(o): os.remove(o)
x=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,o],capture_output=True,text=True)
if not os.path.exists(o): sys.exit('NO OBJECT '+x.stdout[-400:])
def g(p):
    s,y=DC.read(p); i=[i for k,i in DC._key(s).items() if n in str(k[2]) and k[1].startswith('.text')][0]; return bytes(s[i]['raw']),sorted(a for a,b,c in s[i]['rel'])
a,b=g(h),g(o); print(os.path.basename(s),'SAME' if a==b else 'DIFFERS',len(a[0]),len(b[0]),sum(p!=q for p,q in zip(a[0],b[0])))
