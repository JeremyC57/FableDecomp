import sw; from sw import *
def show(src,which=(0,1),fl='/Gr'):
    f=V+'show.cpp'; o=V+'show.obj'; open(f,'w').write(src)
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I',H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o,'-I'+V+'inc','-I'+D+'inc','-I'+H+'/rebuild/include']+fl.split(),capture_output=True,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H),cwd=H)
    for i in which:
        n,x=((OWN,R),(MO,RM))[i]; y=[norm(l[5:]) for l in subprocess.run(['python3',L+'/t/odis.py',o,n],capture_output=True,text=True).stdout.splitlines()]
        print('==',n[:30]); print('\n'.join(difflib.unified_diff(x,y,'retail','ours',lineterm='',n=2)))
