import glob,os
N=dict(l.strip().split('=',1) for l in open(os.environ['L']+'/ip2_ren.txt') if '=' in l)
for a,c,b,p,hdr,tab,ver,dec,off,pre in (
 ('00b9e570','MorphedStaticMesh','StaticMesh','CEnginePrimitiveMorphedStaticMesh','CEnginePrimitiveMorphedStaticMesh','0x012A51B4','0x00B9D8E0',0,'','#define FABLE_RETAIL_CENGINEPRIMITIVESTATICMESH_PASS22\n#define FABLE_RETAIL_CENGINEPRIMITIVEMORPHEDSTATICMESH_EYEDRAW_PASS24\n'),
 ('00bd2b70','MorphedAnimatedMesh','AnimatedMesh','CEnginePrimitiveMorphedAnimatingMesh','CEnginePrimitiveAnimatingMesh','0x012A7C04','0x00BD2920',1,'',''),
 ('00bd2d50','2DMorphedAnimatedMesh','2DAnimatedMesh','CEnginePrimitive2DMorphedAnimatingMesh','CEnginePrimitive2DMorphedAnimatingMesh','0x012A7ADC','0x00BD2BC0',0,'','')):
    C='CEngineInternalPrimitive'+c; B='CEngineInternalPrimitive'+b
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
    t='''// %s::Update(const CEnginePrimitive& primitive, unsigned long flags) -- the base class's Update, then the morph data of the primitive: %scomposite surfaces and hidden materials
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.
// Identity: slot 5 of %s's vftable %s and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: %s::Update %s, CEngineInternalPrimitiveMorphInfo::%sInitialiseCompositeSurfaces 0x00BECBA0, SetHiddenMaterials 0x00BEBE90.
'''%(C,'texture decals, ' if dec else '',N[a],a.upper(),C,tab,B,ver,'InitialiseTextureDecals 0x00BECDE0, ' if dec else '')
    t+='''#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE%s
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
%s%s#include "engine/CEngineTextureMorph.h"
#include "engine/%s.h"
#include "engine/%s.h"
void %s::Update(const CEnginePrimitive& primitive, unsigned long flags)
{
    const %s& morphed = static_cast<const %s&>(primitive);
'''%(c.upper(),'#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_DECALS_PASS26\n' if dec else '',pre,C,hdr,C,p,p)
    if a=='00b9e570': t+='    EnginePrimitiveFlags = flags;\n'
    t+='    %s::Update(primitive, flags);\n'%B
    if dec: t+='    Morph.InitialiseTextureDecals(morphed.TextureDecals);\n'
    t+='    Morph.InitialiseCompositeSurfaces(morphed.TextureMorphs);\n    Morph.SetHiddenMaterials(morphed.HiddenMaterialNames);\n}\n'
    open(f,'w',newline='').write(t)
