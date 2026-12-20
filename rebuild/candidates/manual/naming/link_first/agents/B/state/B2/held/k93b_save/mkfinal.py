import re,sys,os
S='/tmp/claude-0/s/990992108023/scratchpad/p9_b2/k93'
sp=dict(l.rstrip('\n').split('\t') for l in open(S+'/sp.tsv'))
info={
'00b97cb0':("std::vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow -- grow the storage, copy the prefix, fill n copies of x, copy the suffix, free the old block",'cprd_00b97cb0','218 bytes, thiscall, `ret 14h`','RELOCATION_MATCH'),
'00b97e90':("std::vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert -- insert n copies of x at pos (in place when capacity allows, else _M_insert_overflow)",'fi2','300 bytes, thiscall, `ret 0Ch`','RELOCATION_MATCH'),
'00b95fa0':("std::__uninitialized_fill_n<CCountedPointer<CEngineSceneGrid>*, unsigned int, CCountedPointer<CEngineSceneGrid> > -- copy-construct n counted pointers from x into raw storage",'cprd_00b95fa0','46 bytes, __fastcall (ecx first, edx n), `ret 8`','MATCH'),
'00b96760':("std::fill<CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid> > -- assign x to every element of [first, last)",'cprd_00b96760','94 bytes, __fastcall (ecx first, edx last), `ret 4`','RELOCATION_MATCH'),
'00b96920':("std::__destroy_aux<CCountedPointer<CEngineSceneGrid>*> -- run the counted-pointer destructor on [first, last)",'cprd_00b96920','76 bytes, __fastcall (ecx first, edx last), `ret 4`','RELOCATION_MATCH'),
'00b967c0':("std::__copy<CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*, int> -- random-access assignment copy of [first, last) to result",'cprd_00b967c0','115 bytes, __fastcall (ecx first, edx last), `ret 8`','RELOCATION_MATCH'),
'00b95f60':("std::__uninitialized_copy<CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*> -- copy-construct [first, last) into raw storage at result",'cprd_00b95f60','__fastcall (ecx first, edx last), `ret 8`','MATCH'),
}
for a,(title,src,shape,grade) in info.items():
    L=open(S+'/src/'+src+'.cpp').read().splitlines()
    defs=[];body=[];incs=[]
    for l in L:
        if l.startswith('#define'):
            if l not in defs: defs.append(l)
        elif l.startswith('#include'):
            if 'rebuild_abi' not in l: incs.append(l)
        elif l.startswith('//') or not l.strip(): pass
        else: body.append(l)
    hdr=['// '+title,'// Leaf: '+sp[a],
     '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s. %s.'%(a.upper(),shape,grade),
     '// Port (account B link-first, B_SCENEGRIDVEC_1; carried under A\'s batch-3 ruling (3)): the stand-in pointee CUnprovenPointee_00b97cb0 /',
     '//   row-local CCountedPointer model replaced by engine/CCountedPointer.h (FABLE_RETAIL_CCOUNTEDPOINTER + _RELEASEDATA: ReleaseData 0x00B953E0 out',
     '//   of line) + stlport/fable_containers.h. The pointee is CEngineSceneGrid: FableWin.pdb names vector<CCountedPointer<CEngineSceneGrid> > and',
     '//   CEngineSceneMap::ResizeLevels 0x00B94540 / vector ctor 0x00B97AF0 / resize 0x00B98170 bind these instances under that spelling.',
     '//   Explicit instantiation (pick-any); __fastcall helpers through the headers\' existing opt-ins.']
    out=hdr+['#include "rebuild_abi.h"']+defs+incs+body
    open(S+'/final/'+a+'.cpp','w').write('\n'.join(out)+'\n')
