import os,sys,subprocess,glob; import copies7 as Z7; from lib7 import funcs; W=os.environ['W'].rstrip('/')+'/'
for f in sys.argv[1:]:
    o=f[:-3]+'obj'; a=os.path.basename(f)[:8]; os.path.exists(o) and os.remove(o); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o]+(['/Gr'] if 'gr' in f else []),cwd=W,capture_output=True,text=True)
    if not os.path.exists(o): print(a,(r.stdout+r.stderr)[-900:]); continue
    for n,v in sorted(funcs(o).items(),key=lambda x:x[1][0]): 
        e=Z7.eq(v[1],v[2],int(a,16)) or 'EQ'; print(a,'pick' if v[0]==2 else 'strong' if v[0]==0 else v[0],len(v[1]),str(e)[:60],n[:170])
