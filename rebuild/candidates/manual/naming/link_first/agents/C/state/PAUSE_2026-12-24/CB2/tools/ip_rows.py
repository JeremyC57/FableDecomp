"""ip_rows.py: the particle CreateInternalPrimitive rows on the shared headers"""
import glob,subprocess
PRE='''#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveEnums.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_ORIGINAL_TYPES
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_DECLS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_RTTI_SLOTS
#define FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR
'''
MID='''namespace std {
template<> _List_base<long, allocator<long> >::~_List_base();     // 0x0042AB73
}

FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup::CEngineInternalPrimitiveParticleGroup(EEnginePrimitiveType type, unsigned long flags)
    : CEngineInternalPrimitiveBase(type, flags) { }
'''
def ctor(c,b,t,f): return '\nFABLE_FORCEINLINE CEngineInternalPrimitive%s::CEngineInternalPrimitive%s()\n    : CEngineInternalPrimitive%s(%s, %s) { }\n'%(c,c,b,t,f)
E='ENGINE_PRIMITIVE_'
def one(m,c,p='type'): return '\nCEngineInternalPrimitiveBase* CEnginePrimitiveManager%s::CreateInternalPrimitive(EEnginePrimitiveType%s)\n{\n'%(m,' '+p if p else '')
def two(m,g,G,s,Sm): return one(m,g)+'    if (type == %s)\n        return new CEngineInternalPrimitive%s;\n    if (type == %s)\n        return new CEngineInternalPrimitive%s;\n    return 0;\n}\n'%(E+G,g,E+Sm,s)
R={
'00bbea70':(['CENGINEINTERNALPRIMITIVEPARTICLESPRITETRAILGROUP_VIRTUAL_MODEL','CENGINEPRIMITIVEMANAGERPARTICLESPRITETRAILGROUP_CLASS'],['CEngineInternalPrimitiveParticleSpriteTrailGroup','CEnginePrimitiveManagerParticleSpriteTrailGroup'],
  ctor('ParticleSpriteTrailGroup','ParticleGroup',E+'PARTICLE_SPRITE_TRAIL_GROUP','0x88000')+one('ParticleSpriteTrailGroup','',None)+'    return new CEngineInternalPrimitiveParticleSpriteTrailGroup;\n}\n'),
'00bc3410':(['VT_CENGINEINTERNALPRIMITIVEPARTICLEMESHGROUP','CENGINEINTERNALPRIMITIVEPARTICLEMESH_CLASS','CENGINEPRIMITIVEMANAGERPARTICLEMESHGROUP_CLASS','STATICBLOCKS_TEXTURE_HELPERS'],['CEngineInternalPrimitiveParticleMeshGroup','CEngineInternalPrimitiveParticleMesh','CEnginePrimitiveManagerParticleMeshGroup'],
  '\ninline CEngineInternalPrimitiveParticleMesh::~CEngineInternalPrimitiveParticleMesh() { }     // expanded in retail (0x00BC3B20)\n'+ctor('ParticleMeshGroup','ParticleGroup',E+'PARTICLE_MESH_GROUP','0x88000')+ctor('ParticleMesh','Base',E+'PARTICLE_MESH','0x8000')+two('ParticleMeshGroup','ParticleMeshGroup','PARTICLE_MESH_GROUP','ParticleMesh','PARTICLE_MESH')),
'00bb8690':(['VT_CENGINEINTERNALPRIMITIVEPARTICLEDECAL','CENGINEPRIMITIVEMANAGERPARTICLEDECALGROUP','CENGINEPRIMITIVEMANAGERPARTICLEDECALGROUP_OVERRIDES'],['CEngineInternalPrimitiveParticleDecalGroup','CEngineInternalPrimitiveParticleDecal','CEnginePrimitiveManagerParticleDecalGroup'],
  ctor('ParticleDecalGroup','ParticleGroup',E+'PARTICLE_DECAL_GROUP','EPF_DISABLE_OCCLUSION_TESTING')+ctor('ParticleDecal','Base',E+'PARTICLE_DECAL','EPF_DISABLE_OCCLUSION_TESTING')+two('ParticleDecalGroup','ParticleDecalGroup','PARTICLE_DECAL_GROUP','ParticleDecal','PARTICLE_DECAL')),
'00bc1420':(['VT_CENGINEINTERNALPRIMITIVEPARTICLESPRITEGROUP','VT_CENGINEINTERNALPRIMITIVEPARTICLESPRITE','CENGINEPRIMITIVEMANAGERPARTICLESPRITEGROUP'],['CEngineInternalPrimitiveParticleSpriteGroup','CEngineInternalPrimitiveParticleSprite','CEnginePrimitiveManagerParticleSpriteGroup'],
  ctor('ParticleSpriteGroup','ParticleGroup',E+'PARTICLE_SPRITE_GROUP','0x88000')+ctor('ParticleSprite','Base',E+'PARTICLE_SPRITE','0x88000')+two('ParticleSpriteGroup','ParticleSpriteGroup','PARTICLE_SPRITE_GROUP','ParticleSprite','PARTICLE_SPRITE')),
'00bc4cd0':(['PASS22_PARTICLE_LINE_RENDER','PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS','CENGINEPRIMITIVEMANAGERPARTICLELINEGROUP_CLASS','STATICBLOCKS_TEXTURE_HELPERS'],['_quarantine/CEngineInternalPrimitiveParticleLineGroup','_quarantine/CEngineInternalPrimitiveParticleLine','CEnginePrimitiveManagerParticleLineGroup'],
  ctor('ParticleLineGroup','ParticleGroup',E+'PARTICLE_LINE_GROUP','0x88000')+ctor('ParticleLine','Base',E+'PARTICLE_LINE','0x188000')+two('ParticleLineGroup','ParticleLineGroup','PARTICLE_LINE_GROUP','ParticleLine','PARTICLE_LINE')),
'00be1a00':(['VT_CENGINEINTERNALPRIMITIVE2DPARTICLEGROUP','CENGINEPRIMITIVEMANAGERPARTICLEGROUP_CTOR'],['CEngineInternalPrimitive2DParticleGroup','CEnginePrimitiveManager','CEnginePrimitiveManagerParticleGroup'],
  ctor('2DParticleGroup','ParticleGroup',E+'2D_PARTICLE_GROUP','0x80000000')+'''
class CEnginePrimitiveManager2DParticleGroup : public CEnginePrimitiveManagerParticleGroup  { public:
    CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};
'''+one('2DParticleGroup','',None)+'    return new CEngineInternalPrimitive2DParticleGroup;\n}\n'),
}
import sys
for a in sys.argv[1:] or R:
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; old=subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True).stdout
    head=[]
    for l in old.split('\n'):
        if l.startswith('//'): head.append(l)
        else: break
    sw,inc,body=R[a]
    open(f,'w',newline='').write('\n'.join(head)+'\n'+PRE+''.join('#define FABLE_RETAIL_%s\n'%s for s in sw)+''.join('#include "engine/%s.h"\n'%i for i in inc)+MID+body)
