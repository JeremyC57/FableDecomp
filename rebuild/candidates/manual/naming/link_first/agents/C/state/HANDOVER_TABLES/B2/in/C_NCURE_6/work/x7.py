N='SCRATCH/lanes/CB3/nc6/'
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
def rd(r):return open(N+'k/%s.cpp'%r).read()
def wr(r,t):open(N+'t/%s.cpp'%r,'w').write(t.rstrip()+'\n')
t=rd('00707b10');i=t.index('class CDefBase {');j=t.index('void CTCHeroAttachableAppearanceModifiers::GetMeshes')
h=t[:i].replace('#include "engine/NGraphicAppearance_CMeshInfo.h"\n','#include "fable_string.h"\n#include "engine/NGraphicAppearance_CMeshInfo.h"\n')
h=h.replace('#define FABLE_RETAIL_CRGBCOLOUR\n','#define FABLE_RETAIL_CRGBCOLOUR\n'+D('CCHARSTRING CWIDESTRING CCLASS DEF_CLASS_BASE CDEFSTRINGTABLE CTCBASE HERO_MODIFIER_GRAPHICS_PASS29 CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE CTCHEROATTACHABLEAPPEARANCEMODIFIERS_GETMESHES'),1)
b=t[j:].replace('for (const CModifierGraphic* it = Graphics.begin(); it != Graphics.end(); ++it) {','for (std::vector<CModifierGraphic>::const_iterator it = Graphics.begin(); it != Graphics.end(); ++it) {').replace('if (it->PTextureReplacement) {','if (!it->PTextureReplacement.IsNull()) {')
wr('00707b10',h+'namespace NGraphicAppearance { class CPrimitive; }\n#include "engine/CTextureReplacementDef.h"\n#include "engine/CTCHeroAttachableAppearanceModifiers.h"\n\n'+b)
