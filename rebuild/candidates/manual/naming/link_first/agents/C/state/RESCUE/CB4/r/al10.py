# caller rows of C_ALLOC_3 onto the shared headers: keep the top comment, drop the Leaf line's old name, new body
import subprocess,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
files={}
for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split():
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m: files[m.group(1)]=f
def head(r,drop=()):
    out=[]
    for l in open(files[r],encoding='latin1'):
        if not l.startswith('//'): break
        if any(d in l for d in drop): continue
        out.append(l)
    return ''.join(out)
def orig(r): return open(files[r],encoding='latin1').read()
W={}
W['0070b350']=head('0070b350')+'''// Model: the shared engine/CEngineTextureDecal.h and the STLport model of stlport/fable_containers.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CEngineTextureDecal.h"
template void std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal&);
'''
W['00b31c10']=head('00b31c10',('Leaf:',)).replace('// Plan phase 3','// Leaf: ?push_back@?$vector@UCDebugScriptElement@CEngineCamera@@V?$allocator@UCDebugScriptElement@CEngineCamera@@@std@@@std@@QAEXABUCDebugScriptElement@CEngineCamera@@@Z\n// Plan phase 3',1)+'''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CEngineCamera {
public:
    struct CDebugScriptElement {                           // PDB sizeof 0x20
        C3DVector WorldPos;                                 // +0x00
        C3DVector LookVector;                               // +0x0C
        float     FOV;                                      // +0x18
        float     TimeToNextElement;                        // +0x1C
    };
};
template void std::vector<CEngineCamera::CDebugScriptElement>::push_back(const CEngineCamera::CDebugScriptElement&);
'''
W['00656f6d']='''// std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(size_type n, const T& x) -- STLport 4.6 _vector.h
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656F6D, 51 bytes, `ret 8`. Callees: erase(first, last) 0x00656202, _M_fill_insert 0x006568F2; both are the
//   landed vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> > members, which decide the element type (8 bytes).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)
namespace NParticleEngine { class CParticleEmitter; }
template void std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(
    std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::size_type, const CIntelligentPointer<NParticleEngine::CParticleEmitter>&);
'''
t=orig('00646b12')
a=t.index('class C2DVector { public:'); b=t.index('void NPlayerGui::CStatBar::UpdateChangeTexts()')
W['00646b12']=t
t=orig('00706ec0')
W['00706ec0']=t[:t.index('namespace NGraphicAppearance')]+'''#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN_DECL
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CWorld.h"

void CTCHeroAttachableAppearanceModifiers::Copy(const CTCBase& other)
{
    const CTCHeroAttachableAppearanceModifiers& source = static_cast<const CTCHeroAttachableAppearanceModifiers&>(other);
    AppearanceModifiers = source.AppearanceModifiers;
    Changed = true;
    FrameLastChanged = PeekWorld().GetFrame();
}
'''
t=orig('012290c0')
W['012290c0']=t
for r,x in W.items():
    if r in ('00646b12','012290c0'): continue
    open(L+f'in/C_ALLOC_3/src/{r}.cpp','w').write(x)
