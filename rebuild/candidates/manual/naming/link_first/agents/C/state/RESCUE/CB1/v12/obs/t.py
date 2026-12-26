import os,re,subprocess,sys
X=os.environ['L']+'/v12/obs'; T=os.environ['S']+'/wt_cb4'; sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
G='??_GCObserver@NUISystem@@UAEPAXI@Z'
def comp(name,text,flags=''):
    s=X+'/'+name+'.cpp'; o=X+'/'+name+'.obj'; open(s,'w',encoding='latin-1').write(text)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','19','timeout','120','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s,o]+flags.split(),cwd=T,capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=T,FABLE_REPO=T))
    if not os.path.exists(o): return 'no object: '+(re.findall(r'.*(?:error|fatal).*',r.stdout+r.stderr) or ['?'])[0][:150]
    z=subprocess.run(['python3',os.environ['L']+'/t/osy.py',o,'^\\?\\?_GCObserver|^\\?\\?1CComponent@|^\\?\\?1CFrontEndManager@|^\\?\\?1CObserver'],capture_output=True,text=True).stdout
    return ' | '.join(' '.join(l.split()[1:3])[:70] for l in z.split('\n') if l and l.split()[1]!='-')
