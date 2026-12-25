# preok.py FILES.tsv BASE TOOL: in the tree W: nothing that a finished build depends on changed since BASE: the kit's files, every file its rows include, the build tool (byte-equal to TOOL)
import os,re,sys,subprocess
os.chdir(os.environ['W']); f,b,tool=sys.argv[1:4]; K=[l.split('\t')[0] for l in open(f) if l.startswith('rebuild/')]
nc=lambda t:re.sub(r'/\*.*?\*/','',re.sub(r'//[^\n]*','',t),flags=re.S); s=set(); st=[k for k in K if k.endswith(('.cpp','.h'))]
while st:
    x=st.pop()
    if x in s or not os.path.exists(x): continue
    s.add(x)
    for m in re.finditer(r'^\s*#\s*include\s+["<]([^">]+)[">]',nc(open(x,errors='replace').read()),re.M):
        st+=[os.path.normpath('rebuild/src/'+m[1][7:]) if m[1].startswith('../src/') else 'rebuild/include/'+m[1],os.path.normpath(os.path.dirname(x)+'/'+m[1])]
d=set(subprocess.run(['git','diff','--name-only',b,'HEAD'],capture_output=True,text=True,check=True).stdout.split())&(s|set(K))
t=open('tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py','rb').read()==open(tool,'rb').read()
print('files read',len(s),'changed since',b,sorted(d),'tool equal',t); sys.exit(bool(d) or not t)
