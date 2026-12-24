import glob,os
C='CEnginePrimitiveManager'
def src(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
out=[]
def thin(a,cls,p,v,how,sym=None,ident=None,what=None):
    sym=sym or '??_G%s@@UAEPAXI@Z'%cls; A='0x'+a.upper(); P='0x'+p.upper()
    t='''// %s -- %s
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ %s.
// Identity: %s
// Option S thin row: the landed unit %s constructs the class, stores its vftable and emits this function as a pick-any COMDAT with
//   retail's bytes; it is included below with no code of its own.
#include "../%s"
'''%(what or cls+"::`scalar deleting destructor'(unsigned int)",how,sym,A,ident or '%s is slot 0 of the vftable %s, which RTTI gives to %s, and stands in no other table; the class is in the PDB name sets.'%(A,v,cls),P,src(p)[len('rebuild/'):])
    open(src(a),'w',newline='').write(t); out.append(a+'='+sym)
d='then deletes when bit 0 of the flags is set'
thin('00b4a4a0','CEngineLightingManager','00b482a0','0x012A2274','calls ~CEngineLightingManager, '+d)
thin('00b4a480','CEngineLightingManager','00b482a0','','the adjustor thunk of the second base: this -= 12, then the deleting destructor 0x00B4A4A0','??_ECEngineLightingManager@@WM@AEPAXI@Z',
 "0x00B4A480 is slot 0 of the CEngineComponent table of CEngineLightingManager (0x012A223C) and stands in no other table; it jumps to 0x00B4A4A0. The spelling is in Ego_r.pdb and FableWin.pdb.","CEngineLightingManager::`vector deleting destructor' `adjustor{12}'")
thin('00bb18b0',C+'Sprites','00bacf70','0x012A55B4','the implicit destructor is empty down to CBaseClassNonCopyable, which it calls, '+d)
G=C+'ParticleSpriteTrailGroup'
thin('00bbf1a0',G,'00bbeaf0','0x012A5D94','calls ~%s 0x00BBF1C0, '%G+d)
thin('00bbf1c0',G,'00bbeaf0','','implicit: releases the trail manager pointer, the four shaders and the shader array, then the root base','??1%s@@UAE@XZ'%G,
 'its only caller is the deleting destructor 0x00BBF1A0, slot 0 of the vftable 0x012A5D94 that RTTI gives to the class; members as in the constructor 0x00BBEAF0. The spelling is in the PDB name sets. Was a row-local ...NativeView model.','%s::~%s()'%(G,G))
thin('00bc5400',C+'ParticleLineGroup','00bc4d90','0x012A6590','calls ~%sParticleLineGroup 0x00BC5420, '%C+d)
thin('00beda90',C+'MeshBase','00bebc30','0x012A815C','the implicit destructor adds nothing to ~%sOcclusionBase 0x00B38590, which it calls, '%C+d)
for a,c,h,v in (('00baa4d0','RepeatedZSprites','REPEATEDZSPRITES','0x012A5314'),('00bbddc0','ParticleSpriteTrailGroup','PARTICLESPRITETRAILGROUP','0x012A5D94')):
    s='?RenderSubPrimitive@%s%s@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z'%(C,c)
    open(src(a),'w',newline='').write('''// %s%s::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType) -- empty: this manager draws no sub-primitives
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 3 bytes (`ret 8`).
// Identity: slot 5 of %s%s's vftable %s and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGER%s
#include "engine/CEnginePrimitiveManager%s.h"
void %s%s::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType)
{
}
'''%(C,c,s,a.upper(),C,c,v,h,c,C,c)); out.append(a+'='+s)
open(os.environ['L']+'/pm_ren.txt','w').write('\n'.join(out)+'\n')
