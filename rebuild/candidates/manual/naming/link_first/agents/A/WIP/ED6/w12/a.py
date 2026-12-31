"""w12/a.py : the texts of 12A that C did not write, from the head into stage w/12v"""
import os,re,glob
W=os.environ['W'].rstrip('/')+'/'; ST=os.environ['N']+'/w/12v/'
def src(a): return glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def put(a,*subs):
    p=src(a); t=open(p,encoding='latin1',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for s in subs:
        o,n=s[:2]; c=s[2] if len(s)>2 else 1
        assert t.count(o)==c,(a,o[:70],t.count(o)); t=t.replace(o,n)
    d=ST+p[p.index('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
# the four ConstantFPS rows: spellings as FableWin.exe has them (v_fps2.py, each measured with spell.py)
import importlib.util
sp=importlib.util.spec_from_file_location('v',os.environ['S']+'/keep/ED6/w12/v_fps2.py'); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
for a,k in (('0075aec0','local'),('006d8580','ref_decay_cull'),('0057cb7e','n0'),('008c6db0','frames')):
    p=src(a); crlf=b'\r\n' in open(p,'rb').read(); t=m.V(a)[k]
    t=re.sub(r'g_[fF]ramesPerSecond','CMainGameComponent::ConstantFPS',t)      # what is left stands in comments
    t=t.replace('#include "engine/CMainGameComponent.h"\n','#include "engine/CMainGameComponent.h"      // GetConstantFPS() reads ConstantFPS 0x01375550\n',1)
    d=ST+p[p.index('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
put('0066bc10',('extern bool          g_bSoundEnabled;                  // 0x0137E974\n',''),('extern unsigned long g_InvalidSoundHandle;             // 0x0129D25C','extern const unsigned long INVALID_SAMPLE_ID;          // 0x0129D25C'),
 ('g_bSoundEnabled','EnableCriteriaSounds',2),('g_InvalidSoundHandle','INVALID_SAMPLE_ID',4),('#define FABLE_RETAIL_CTCSOUNDPLAYER_CRITERIA\n','#define FABLE_RETAIL_CTCSOUNDPLAYER_CRITERIA\n#define FABLE_RETAIL_CTCSOUNDPLAYER_ENABLECRITERIASOUNDS\n'))
put('006de280',('extern unsigned long g_InvalidSoundHandle;                               // 0x0129D25C (the established descriptive spelling)','extern const unsigned long INVALID_SAMPLE_ID;                            // 0x0129D25C (descriptive name)'),('g_InvalidSoundHandle','INVALID_SAMPLE_ID'))
put('0099ebf0',('#include "fable_string.h"\n','#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'),('storage_','PStringData',3),('g_CCharStringInstanceCount_013BD800','NoStrings'))
put('00b03ca0',('extern float g_ArcCosTable[1026];       // 0x013CB530','extern float GFastArcCosTable[1026];    // 0x013CB530 (the PDB name engine/GFFastArcCos.h binds)'),('g_ArcCosTable','GFastArcCosTable',2))
