import os
R=os.environ['L']+'/r/C_FILLINSERT_1/'; V=R+'v/lm/'
D=lambda s: ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
G='GROUP_REMAP_PASS29 STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 STLP_FILL_FASTCALL STLP_PASS22_COPY_BACKWARD_FASTCALL STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 STLP_DESTROY_AUX_FASTCALL CCOUNTEDPOINTER CCOUNTEDPOINTER_RELEASEDATA STLP_VECTOR STLP_VECTOR_FILL_INSERT_DECL_ONLY'
G2='STLP_DESTROY_AUX_FASTCALL CCOUNTEDPOINTER CCOUNTEDPOINTER_RELEASEDATA STLP_VECTOR STLP_VECTOR_FILL_INSERT_DECL_ONLY'
CP='#include "engine/CCountedPointer.h"\n#include "stlport/fable_containers.h"\nclass %s;\ntemplate void std::vector<CCountedPointer<%s> >::resize(unsigned int, const CCountedPointer<%s>&);\n'
W={}
for a,c in (('00b83fc0','CParticleSimulation'),('00b98170','CEngineSceneGrid')):
    for n,g in (('g',G),('s',G2),('t',G2+' STLP_COPY_NOINLINE')): W[a+'.'+n]=D(g)+CP%(c,c,c)
C='STLP_VECTOR STLP_VECTOR_FILL_INSERT_DECL_ONLY'
E3='template void std::vector<C3DVector>::resize(unsigned int, const C3DVector&);\n'
for n,g in (('a',C),('b',C+' STLP_COPY_NOINLINE'),('c',C+' STLP_COPY_PTRS_FALSE_FASTCALL_DECL')): W['0075c040.'+n]=D(g)+'#include "engine/C3DVector.h"\n#include "stlport/fable_containers.h"\n'+E3
W['0075c040.d']=D(C+' C3DVECTOR_VECTOR_RESIZE_OUTOFLINE')+'#include "stlport/fable_containers.h"\n#include "engine/C3DVector.h"\n'+E3
for n,g in (('a',C),('b',C+' STLP_COPY_NOINLINE')):
    W['009d4010.'+n]=D(g)+'#include "stlport/fable_containers.h"\n#include "engine/CBankFile.h"\ntemplate void std::vector<CBankFile::CRuntimeData>::resize(unsigned int, const CBankFile::CRuntimeData&);\n'
    W['0081d9f0.'+n]=D(g+' CCHARSTRING DEF_CLASS_BASE')+'#include "engine/CSkeletalMorphs.h"\ntypedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;\ntemplate void std::vector<CMorph>::resize(unsigned int, const CMorph&);\n'
W['007b5210.a']=D(C+' STLP_VECTOR_ERASE_RANGE_OUTOFLINE CCRIMEWAITINGFORBRIBE_DEFAULT_CTOR')+'#include "engine/CCrimeWaitingForBribe.h"\n#include "stlport/fable_containers.h"\ntemplate void std::vector<CCrimeWaitingForBribe>::resize(unsigned int);\n'
for k,t in W.items(): open(V+k+'.cpp','w').write(t)
