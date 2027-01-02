"""varr.py : wrong variants of 0x006B42F0 CEnvironment::RenderUpdate; each is compiled, and the row's test must reject it. Run: . e.sh; PYTHONPATH=$KEEP python3 varr.py"""
import os,re,sys,subprocess; K=os.environ['L']+'/kit_CLEAN/ru/'; W=os.environ['W'].rstrip('/')+'/'; P='00/6b/CEnvironment_RenderUpdate_006b42f0'
T=open(K+'st/rebuild/src/compiled/'+P+'.cpp').read(); i0=T.index('void CEnvironment::RenderUpdate'); V=[]
def v(a,b,nth=0,why=''):
    j=i0-1
    for _ in range(nth+1): j=T.index(a,j+1)
    V.append((T[:j]+b+T[j+len(a):],'%s -> %s%s'%(a,b or 'nothing',' (no. %d)'%(nth+1) if nth else '')))
v('!PassedFirstUpdate','PassedFirstUpdate'); v('Update(0.0f);','Update(1.0f);'); v('Update(0.0f);',''); v('GFLimit(frame_fraction, 0.0f, 1);',''); v('0.0f, 1)','0.0f, 2)'); v('0.0f, 1)','-4.0f, 1)'); v('1.0f - frame','2.0f - frame'); v('resize(6)','resize(7)'); v('resize(6)','resize(5)'); v('static NEnv','NEnv')
v('channel < 6','channel < 5'); v('channel = 0','channel = 1'); v('i < 19','i < 18'); v('i < 30','i < 29'); v('i < 3;','i < 2;'); v('i = 0; i < 19','i = 1; i < 19'); v('i = 0; i < 30','i = 1; i < 30'); v('i = 0; i < 3;','i = 1; i < 3;'); v('Colours[i];','Colours[0];'); v('Scalers[i];','Scalers[0];'); v('TextureSets[i];','TextureSets[0];')
for n in range(3): v('ThemeChannels[channel]','ThemeChannels[0]',n)
v('PrevGameTickState.BlendedTheme','GameTickState.BlendedTheme'); v(', GameTickState.BlendedTheme',', PrevGameTickState.BlendedTheme'); v('BlendedTheme[channel], frame_fraction','BlendedTheme[channel], one_minus_frame_fraction'); v('GameTickState.BlendedTheme[channel], f','GameTickState.BlendedTheme[0], f')
for m in('Time','WindDirection','WindSpeed','ThemeWindDirection','ThemeWindSpeed','SunVector','MoonVector','DiffuseVector'):
    l=re.search(r'    InterpolatedEnvironmentParams\.%s = .*\n'%m,T).group(0); o={'Time':'WindSpeed','WindSpeed':'ThemeWindSpeed','ThemeWindSpeed':'WindSpeed','WindDirection':'ThemeWindDirection','ThemeWindDirection':'WindDirection','SunVector':'MoonVector','MoonVector':'DiffuseVector','DiffuseVector':'ShadowVector'}[m]
    v(l,''); v(l,l.replace(' PrevGame',' Game')); v(l,l.replace('+ Game','+ PrevGame')); v(l,l.replace('.%s * one'%m,'.%s * one'%o)); v(l,l.replace('.%s * frame'%m,'.%s * frame'%o)); v(l,l.replace('one_minus_frame','frame')); v(l,l.replace('+','-')); v(l,l.replace('.%s = '%m,'.%s = '%o))
for m in('Sun','Moon','Diffuse'): v('InterpolatedEnvironmentParams.%sVector.Acc'%m,'InterpolatedEnvironmentParams.ShadowVector.Acc'); v('InterpolatedEnvironmentParams.%sVector.AccurateNormalise();'%m,'')
for m in('RadialBlur','Displacement'): l=re.search(r'    InterpolatedEnvironmentParams\.ScreenEffectParams\.%s = .*\n'%m,T).group(0); v(l,''); v(l,l.replace('(frame_','(one_minus_frame_'))
v('FilterParameters(frame_','FilterParameters(one_minus_frame_')
for m in('Alpha','Saturation','Contrast','Brightness','Tint'): v('colour_filter.%s = screen_filter.%s;'%(m,m),'')
for a,b in(('Alpha','Contrast'),('Saturation','Alpha'),('Contrast','Brightness'),('Brightness','Saturation')): v('screen_filter.%s;'%a,'screen_filter.%s;'%b)
v('CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().SetScreenColourFilter(colour_filter);','')
os.makedirs(K+'w',exist_ok=True); R=[]
for n,(x,w) in enumerate([(T,'the row')]+V):
    open(K+'w/v.cpp','w').write(x); o=K+'w/v.obj'; os.path.exists(o) and os.remove(o)
    r=subprocess.run(['python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',K+'w/v.cpp',o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    s='NO_OBJECT' if not os.path.exists(o) else subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',o,K+'st/rebuild/tests/'+P+'_test.cpp','006b42f0_TEST PASS',K+'w'],capture_output=True,text=True).stdout.split()[0]
    R.append('006b42f0\t%s\t%s'%(s,' '.join(w.split()))); (s!='FAIL') and print(n,R[-1],flush=True)
open(K+'variants.tsv','w').write('\n'.join(R)+'\n'); print(len(V),'variants,',sum('\tFAIL\t' in r for r in R),'rejected')
