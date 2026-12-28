import os,re,subprocess,csv,concurrent.futures as cf
S=os.environ['S'];W=os.environ['W'];L=os.environ['L'];d=S+'/census/cache'
# newest census file per row that refers to CScriptThing's table and one of the two predicates' tables
r=subprocess.run("grep -lF '??_7CScriptThing@@6B@' -r %s | xargs grep -lE '\\?\\?_7CIsThing(Conscious|Alive)@NScript'"%d,shell=True,capture_output=True,text=True).stdout.split()
new={}
for f in r:
    a=os.path.basename(f)[:8]
    if a not in new or os.path.getmtime(f)>os.path.getmtime(new[a]): new[a]=f
rows=sorted(new); print(len(rows),'rows')
import glob
FL={}
o=S+'/tmp1/ec/bo'; os.makedirs(o,exist_ok=True)
def run(a):
    s=glob.glob(W+'/rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a))
    if not s: return a,'no source'
    t=open(s[0],errors='replace').read(); m=re.search(r'^// Flags: *(.*)$',t,re.M); fl=(m.group(1).split() if m else ['/O2','/Oy','/W3']); fl=[x for x in fl if x.startswith('/')]
    ob=o+'/%s.obj'%a
    if not os.path.exists(ob): subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s[0],ob]+fl,cwd=W,capture_output=True)
    if not os.path.exists(ob): return a,'not compiled'
    h=subprocess.run(['python3',L+'/t/homes.py',ob],capture_output=True,text=True).stdout
    bad=[k for k in ('??_GCScriptThing@@','??_GCIsThingConscious@','??_GCIsThingAlive@') if 'DIFFERS '+k in h]
    b=open(ob,'rb').read(); has=[k for k in ('??_GCScriptThing@@UAEPAXI@Z','??_GCIsThingConscious@NScript@@UAEPAXI@Z','??_GCIsThingAlive@NScript@@UAEPAXI@Z') if k.encode() in b]
    return a,('BOTH RIGHT ' if not bad and len(has)>1 else 'bad %s '%bad)+' '.join(x[4:20] for x in has)+' '+' '.join(fl)
with cf.ThreadPoolExecutor(5) as ex:
    for a,x in ex.map(run,rows): print(a,x)
