"""hdr.py : the four rows that the header gate warns about, on the shared headers: own function and every copy with an address against Fable.exe"""
import os,sys,re,subprocess; sys.argv=['x']*3; sys.path[:0]=[os.environ['K'],os.environ['KEEP']+'/used2']; from names import *; from src import LEAF,RAW,FLAGS; import copies7 as Z7; from lib7 import funcs
W=os.environ['W'].rstrip('/')+'/'; K=os.environ['K'].rstrip('/')+'/'
def go(a,lab,t):
    p=K+'hx.cpp'; o=K+'hx.obj'; open(p,'w').write(t); os.path.exists(o) and os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o,*FLAGS.get(a,())],env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    if not os.path.exists(o): print('==',a,lab,'COMPILE',(r.stdout+r.stderr)[-700:]); return
    F=funcs(o); v=F.get(LEAF[a]); print('==',a,lab,'own:',Z7.eq(v[1],v[2],int(a,16)) or 'EQ' if v else 'missing',len(v[1]) if v else '')
    for n in F:
        x=ADDR(n)
        if x and n!=LEAF[a]: print('    ',x,(Z7.eq(F[n][1],F[n][2],int(x,16)) or 'EQ'),n[:80])
    U=[x['name'] for x in coff(o)[1].values() if x['cls']==2 and x['sec']==0]; print('     undefined without address',[u[:90] for u in U if not ADDR(u) and not u.startswith(('__','??_C'))])
if __name__=='__main__':
    R=RAW
    t=R['0053cef6']; i=t.index('class C2DVector {'); j=t.index('};\n',i)+3; go('0053cef6','C2DVector.h',t[:i]+'}X'.replace('}X','')+t[j:].replace('namespace NUISystem {','#include "engine/C2DVector.h"\nnamespace NUISystem {',1))
    t=R['0066ccc0']; go('0066ccc0','C2DBoxI.h + CRGBColour.h',t.replace('class C2DBoxI { public: long TLX, TLY, BRX, BRY; };\n','#include "engine/C2DBoxI.h"\n').replace('class CRGBColour { public: unsigned char B, G, R, A; };\n','#include "engine/CRGBColour.h"\n'))
    i=t.index('class CTexture { public:'); j=t.index('};\n',i)+3; u=t[:i]+'#define FABLE_RETAIL_CTEXTURE\n#include "engine/CTexture.h"\n'+t[j:]; u=u.replace('class C2DBoxI { public: long TLX, TLY, BRX, BRY; };\n','#include "engine/C2DBoxI.h"\n').replace('class CRGBColour { public: unsigned char B, G, R, A; };\n','#include "engine/CRGBColour.h"\n'); go('0066ccc0','with CTexture.h',u)
    h=''.join(l+'\n' for l in R['004f932c'].split('\n') if l.startswith('//'))
    S='#define FABLE_RETAIL_CATTACKHISTORYCOMBO\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL\n#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE\n#define FABLE_RETAIL_STLP_VECTOR_C\n%s#include "engine/CAttackHistoryCombo.h"\n#pragma optimize("s", on)\ntemplate std::vector<CAttackHistoryCombo>& std::vector<CAttackHistoryCombo>::operator=(const std::vector<CAttackHistoryCombo>&);\n'
    go('004f932c','shared',h+S%''); go('004f932c','shared, aux defined',h+(S%'').replace('_FASTCALL_DECL','_FASTCALL'))
    t=R['00b67ec0']; i=t.index('class CEngineLandscapeRenderer {'); j=t.index('};\n',i)+3
    u=t[:i].replace('#include "stlport/fable_containers.h"\n','#define FABLE_RETAIL_CENGINELANDSCAPERENDERER\n#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED\n#include "engine/CEngineLandscapeRenderer.h"\n')+t[j:]
    u=u.replace('FrameForegroundTexturePriorities','FastForegroundTextureLoadInfo.TextureIDToMinPatchDistanceSquared').replace('FrameForegroundTextureFlags','FastForegroundTextureLoadInfo.CurrentTextureLODLevels').replace('FrameForegroundTexturesUsed.push','FastForegroundTextureLoadInfo.TexturesUsedThisFrame.push'); go('00b67ec0','CEngineLandscapeRenderer.h',u)
