import os,subprocess,sys; T=os.environ['T']+'/'; K=os.environ['K']
def run(k,x,A=('00b2d330=UpdateDiskCacheTexture','0041c260=GetFrame@CGraphicInfoFrame')):
    open(T+k+'.cpp','w').write(x); r=subprocess.run(['bash',K+'/cc.sh',T+k+'.cpp',T+k+'.obj'],capture_output=True,text=True); q=subprocess.run(['python3',K+'/chk.py',T+k+'.obj',*A],capture_output=True,text=True).stdout
    print(k,(r.stdout+r.stderr)[-200:] if 'error' in r.stdout+r.stderr else '',[(s.split()[1],s.split('|')[1]) for s in q.split('\n') if '|' in s],flush=True)
