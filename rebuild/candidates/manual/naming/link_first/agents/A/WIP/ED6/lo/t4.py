"""t4.py : trial texts w/lt4: the decal pair with an inline ~CDecal, the water pair as one unit"""
import os,re
src=open(os.environ['S']+'/keep/ED6/lo/t2.py').read(); exec(src[:src.index("put('00406880'")].replace('w/lt2/','w/lt4/'))
I=W+'rebuild/include/engine/'; os.makedirs(D+'rebuild/include/engine',exist_ok=True)
def hdr(n,x,y):
    h=open(I+n,encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in h else '\n'; x=x.replace('\n',nl); assert h.count(x) in(1,2),(n,h.count(x)); i=h.rindex(x); open(D+'rebuild/include/engine/'+n,'w',encoding='latin1',newline='').write(h[:i]+y.replace('\n',nl)+h[i+len(x):])
hdr('CParticleSystem.h','#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES\n','#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLDECALS\n void DeleteAllDecals();                                              // 0x00AF5770\n#endif\n#ifdef FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES\n')
hdr('CDecal.h','class CDecal {\npublic:\n    ~CDecal();                                                           // 0x00AF7C10\n    virtual void Delete(); ','class CDecal {\npublic:\n#ifdef FABLE_RETAIL_CDECAL_INLINE_DTOR\n    ~CDecal() {}                                                         // expanded in 0x00AF5770; out of line 0x00AF7C10\n#else\n    ~CDecal();                                                           // 0x00AF7C10\n#endif\n    virtual void Delete(); ')
t=rt('00af5430'); m='    decal->ClearAll();\n}\n'
u='''
void CParticleSystem::DeleteAllDecals()
{
    std::list<CDecal*>::iterator it = Decals.begin();
    while (it != Decals.end()) {
        ClearDecal(it);
        delete *it;
        it = Decals.erase(it);
        --NoActiveDecals;
    }
    Decals.clear();
    NoActiveDecals = 0;
}
'''
t=t.replace(m,m+u).replace('#include "engine/CParticleSystem.h"','#define FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLDECALS\n#define FABLE_RETAIL_CDECAL_INLINE_DTOR\n#include "engine/CParticleSystem.h"'); put('00af5430',t); put('00af5770',t)
t=rt('00b76bc0'); i=t.index('        // the body of SetupBackgroundShaderConstantsAndFog'); j=t.index('    NEngineInternal::GPShaderRenderManager->SetBoneMatrixCount(4);'); k=t.index('PrepareForRender(0x604);\n',j)+len('PrepareForRender(0x604);\n'); f='void CEngineWaterRenderer::RenderBackground(const float time)\n'
t=t[:i]+'        SetupBackgroundShaderConstantsAndFog();\n'+t[k:]; B=rt('00b76bc0')[j:k]; t=t.replace(f,'void CEngineWaterRenderer::SetupBackgroundShaderConstantsAndFog()\n{\n'+B+'}\n\n'+f); put('00b76bc0',t); put('00b7f0f0',t)
open(D+'rows','w').write('\n'.join(R)+'\n')
