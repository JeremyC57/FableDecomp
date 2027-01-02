from look import *; from sw import ALL; from pdbtext import HEAD,body
i=HEAD.index('#define'); t=HEAD[:i]+''.join('#define FABLE_RETAIL_%s\n'%x for x in ALL+['CGRAPHICINFO_GETBANK_PRIVATE','STLP_DESTROY_FASTCALL'])+HEAD[i:]+body(bi=1,ti=1,cm=1,bl=1,rh=2)
F=cc(t,'n330q'); [print(len(F[s][1]),s[:100]) for s in F if 'estroy@' in s or 'estroy_aux' in s]; a='?UpdateDiskCacheTexture@CEngineSurfaceCompositionManager@@AAE_NAAVCCompositeSurfaceCache@@K_N@Z'; print(Z7.eq(F[a][1],F[a][2],0xb2d330) or 'EQ'); b='??$_Destroy@VCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@@Z'; print(Z7.eq(F[b][1],F[b][2],0xb2eec0) or 'EQ')
d=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
t=d('CGRAPHICFRAME CGRAPHICFRAME_GETTEXTURE CGRAPHICFRAME_DTOR_FORCEINLINE STLP_DESTROY_FASTCALL STLP_DESTROY_AUX_FASTCALL')+'''#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
template void __fastcall std::__destroy_aux(CGraphicFrame*, CGraphicFrame*, const std::__false_type&);
'''
show('b2efb0',cc(t,'nefb0'))
