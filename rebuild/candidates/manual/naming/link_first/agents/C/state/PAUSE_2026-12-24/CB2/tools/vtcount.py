"""vtcount.py KIT OBJDIR (cwd = kit tree at the kit's base): wrong table slots per row before / now with the kit's names"""
import sys,os,re,subprocess
from concurrent.futures import ThreadPoolExecutor
K=os.environ['KITS']+'/'+sys.argv[1]; D=sys.argv[2]; LT=os.environ['LT']; R=[l[:8] for l in open(K+'/SELF_SYMBOLS.tsv') if re.match(r'[0-9a-f]{8}\t',l)]
e=dict(os.environ,VTG_EXTRA=K+'/SELF_SYMBOLS.tsv')
def vt(p,e): return subprocess.run(['python3',LT+'/coordinator/vtgate2.py',p],capture_output=True,text=True,env=e).stdout if os.path.exists(p) else ''
def f(a): return a,vt('%s/%s.head.obj'%(D,a),os.environ),vt('%s/%s.new.obj'%(D,a),e)
x=y=o=ok=ho=0
with ThreadPoolExecutor(2) as E:
    for a,h,n in E.map(f,R):
        h=re.sub(r'(?m)^VTG_EXTRA.*\n','',h); n=re.sub(r'(?m)^VTG_EXTRA.*\n','',n); bh=len(re.findall(r'(?m)^  \d+ BAD ',h)); bn=len(re.findall(r'(?m)^  \d+ BAD ',n)); x+=bh; y+=bn; q='??_7' in n; o+=q; ok+=q and 'GATE2 OK' in n; ho+='??_7' in h
        print(a,'before',bh,'BAD' if '??_7' in h and 'GATE2 OK' not in h else '','now',bn,'BAD' if q and 'GATE2 OK' not in n else '',' '.join(sorted(set(re.findall(r'(\?\?_7\S+) retail (\w+)',n) and [m[0]+'='+m[1] for m in re.findall(r'(\?\?_7\S+) retail (\w+)',n)])))[:300],flush=True)
print('wrong before',x,'now',y,'| objects with tables',ho,'->',o,'ok now',ok)
