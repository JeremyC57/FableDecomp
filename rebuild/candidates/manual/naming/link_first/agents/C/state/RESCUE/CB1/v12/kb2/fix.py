import os,re,glob
X=os.environ['L']+'/v12/kb2/new/rebuild/src/compiled/'
def rd(p): return open(p,encoding='latin-1',newline='').read()
def ed(a,*r):
    p=glob.glob(X+'*/*/*_%s.cpp'%a)[0]; t=rd(p)
    for x,y in r: assert t.count(x)==1,(a,t.count(x),x[:70]); t=t.replace(x,y)
    os.remove(p); open(p,'w',encoding='latin-1',newline='').write(t)
H='libpk/CStreamSoundBank.h'; G='libpk/CLoadLog.h'
ed('00c2e7a0',(H+' (CLoadLog::AddMessage)',G+' (CLoadLog::AddMessage)'))
ed('00c2e4d0',(H+' CLoadLog',G))
ed('00c2e610',(H+' CLoadLog::AddMessage',G+' CLoadLog::AddMessage'))
ed('00c2eb00',(H+' CLoadLog;',G+';'))
ed('00c308a0',(H+' declares it',G+' declares it'),('#include "%s"'%H,'#include "%s"'%G),('#define FABLE_RETAIL_BANK_CLASS\n',''))
ed('00c3ab50',(H+': ?Add',G+': ?Add'),('#include "%s"'%H,'#include "%s"'%G),('#define FABLE_RETAIL_BANK_CLASS\n',''))
ed('00c3b0e0',(H+': ?Add',G+': ?Add'))
ed('00c30be0',('CStreamSoundBank.h types CLoadLog','CLoadLog.h types CLoadLog'))
ed('00c0f8e0',('CScriptHost 00c0edf0 installs','CStreamSoundBank 00c0edf0 installs'),('QueueEvent 00c0e9e0','AddDeferredTrigger 00c0e9e0'),('slot 4 00c0e6b0 retrieves one by type','slot 4 00c0e6b0 retrieves one by key'))
ed('00c12e50',('(CStreamSoundBank, not CStreamSoundBank)','(CStreamSoundBank)'))
ed('00c2e140',('class CScriptHost;','class CStreamSoundBank;'),('    CStreamSoundBank* m_pManager;                  // +0x04','    CStreamSoundBank* m_pManager;               // +0x04'))
N=0
for p in glob.glob(X+'00/c*/*.cpp'):
    t=rd(p); 
    if 'CScriptHost' not in t: continue
    u=re.sub(r'(?m)^(// Naming \(kit C_BANK_CLASS_1, [\d-]+\): )the self was (\?(\w+)@\S*CScriptHost\S*)$',lambda m:m[1]+'the self was a %s with the older descriptive class name of the bank in it.'%m[3],t)
    u=re.sub(r"The self was \?\?0CBankProcessor@@QAE@PAVCBankData@@PAVCScriptHost@@PAVCLoadLog@@@Z; CBankData","The self had CBankData as a class and the bank's older descriptive class name in it; CBankData",u)
    if u!=t: os.remove(p); open(p,'w',encoding='latin-1',newline='').write(u); N+=1
print(N)
