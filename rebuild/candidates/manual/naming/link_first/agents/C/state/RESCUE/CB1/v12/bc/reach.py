import os,re,subprocess,glob
L=os.environ['L']; D=L+'/v12/bc/'; W=os.environ['S']+'/wt_coord'; S=os.environ['S']; T=L+'/pm/hpk_C_BANK_CLASS_1/t/rebuild/include'
r=[];n=0
for p in sorted(glob.glob(D+'src/*.cpp')+glob.glob(D+'test/*.cpp')):
    if os.path.islink(p): continue
    q=subprocess.run(['cpp','-dD','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',D+'inc','-I',T,'-I',S+'/stubinc_equiv','-idirafter',W+'/rebuild/include',p],capture_output=True,text=True,errors='replace').stdout; n+=1
    inc=set(re.findall(r'(?m)^# \d+ "([^"]+)"',q)); h=lambda x:any(i.endswith('libpk/'+x) for i in inc); sw=bool(re.search(r'(?m)^#define FABLE_RETAIL_BANK_CLASS$',q))
    if h('CScriptHost.h'): print(p.split('/bc/')[1],'reaches CScriptHost.h','SWITCH' if sw else 'no switch','AND CLoadLog.h' if h('CLoadLog.h') else '','word %d'%len(re.findall(r'\bCScriptHost\b',re.sub(r'(?m)^#.*','',q))))
print('files',n)
