import os,sys,subprocess; A=sys.argv[1:]; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs
W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_SUB/'
SS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t'); len(q)>1 and SS.setdefault(q[1],q[0])
def go(tag,x):
    c=K+'o/%s.cpp'%tag; o=K+'o/%s.obj'%tag; open(c,'w').write(x); os.path.exists(o) and os.remove(o); r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'hdr'),capture_output=True,text=True)
    if not os.path.exists(o): print(tag,'NO OBJECT',(r.stdout+r.stderr)[-1500:]); return
    F=funcs(o); print(tag,len(F),'functions')
    for k,a in (('??1CPlayerGui@@UAE@XZ',0x43a570),('??1CSubtitleRenderer@@UAE@XZ',0x443e20)): print('  ',k,(len(F[k][1]),F[k][0],Z7.eq(F[k][1],F[k][2],a) or 'EQ') if k in F else 'not there')
    for k in F:
        if k in SS: 
            z=Z7.eq(F[k][1],F[k][2],int(SS[k],16)); print('   copy' if z=='' or not z else '   DIFF',SS[k],len(F[k][1]),z,k[:110])
    return F
H=subprocess.run(['git','-C',W,'show','origin/FullDecomp:rebuild/src/compiled/00/43/CPlayerGui_CPlayerGui_0043a570.cpp'],capture_output=True,text=True).stdout
if __name__=='__main__':
    go('head',H)
    N=H.replace('#define FABLE_RETAIL_CSUBTITLERENDERER_DTOR\n','#define FABLE_RETAIL_CSUBTITLERENDERER_IMPLICIT_DTOR\n#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY\n#define FABLE_RETAIL_STLP_QUEUE\n'); go('imp',N)
