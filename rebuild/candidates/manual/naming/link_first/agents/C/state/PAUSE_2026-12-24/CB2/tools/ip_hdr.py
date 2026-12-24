"""ip_hdr.py: my add-only additions to the IPRIM headers on top of plan C5's blocks: the default constructor (switch FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR); a true
container-bearing particle group (..._ORIGINAL_TYPES) is not replaced by the flat complete one"""
import re
D='rebuild/include/engine/'
C={'ParticleSpriteTrailGroup':'0x00BBEA70','ParticleMeshGroup':'0x00BC3410','2DParticleGroup':'0x00BE1A00','ParticleDecal':'0x00BB8690','ParticleSpriteGroup':'0x00BC1420','ParticleSprite':'0x00BC1420','_quarantine/ParticleLineGroup':'0x00BC4CD0','_quarantine/ParticleLine':'0x00BC4CD0'}
for k,at in C.items():
    q,_,c=k.rpartition('/'); n='CEngineInternalPrimitive'+c; p=D+(q+'/' if q else '')+n+'.h'; t=open(p,newline='').read(); o=t
    # guard
    a='#ifndef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLEGROUP\n'
    t=t.replace(a,'#if !defined(FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLEGROUP) && !defined(FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLEGROUP_ORIGINAL_TYPES)\n')
    # constructor in the last (typed) class of the header
    hs=[m for m in re.finditer(r'(?m)^class %s ?: public [^\n]*\{\n'%n,t)]; assert hs,n
    h=hs[-1]; s='''#ifdef FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR
public:
    // Opt-in (row %s): both PDBs ??0%s@@QAE@XZ; expanded in retail. A declaration only, no layout change.
    %s();
#endif
'''%(at,n,n)
    t=re.sub(r'(?s)#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEPARTICLESPRITETRAILGROUP_CTOR\n.*?#endif\n','',t) if c=='ParticleSpriteTrailGroup' else t
    if 'FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR' not in t:
        h=[m for m in re.finditer(r'(?m)^class %s ?: public [^\n]*\{\n'%n,t)][-1]; t=t[:h.end()]+s+t[h.end():]
    if t!=o: open(p,'w',newline='').write(t); print(p)
