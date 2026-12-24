import glob,os,subprocess,sys
p=glob.glob('rebuild/src/compiled/00/a5/*_00a5c570.cpp')[0]; S0=open(p).read()
i=S0.index('void CSimpleMemoryPool::ClearMemoryBlocks()'); e=S0.index('\n}\n',i)+3; H=S0[i:S0.index('{',i)]
B={'cur':S0[i:e]}
B['fw']=H+'''{
    if (FirstMemoryBlock) {
        if (FirstMemoryBlock->OwnsData) {
            CMemoryBlock* block = FirstMemoryBlock;
            while (block) {
                CMemoryBlock* next = block->NextBlock;
                delete block;
                block = next;
            }
        } else {
            delete FirstMemoryBlock;
        }
        FirstMemoryBlock = 0;
    }
}
'''
B['fwfor']=B['fw'].replace('CMemoryBlock* block = FirstMemoryBlock;\n            while (block) {','for (CMemoryBlock* block = FirstMemoryBlock; block;) {')
J={'cur':lambda s:s,
 'free1':lambda s:s.replace('InsertFreeArea(CreateArea(FirstMemoryBlock->BlockData, FirstMemoryBlock->BlockSize));\n    } else','CMemoryBlock* block = FirstMemoryBlock;\n        InsertFreeArea(CreateArea(block->BlockData, block->BlockSize));\n    } else'),
 'inhead':lambda s:s}
A=[x.strip() for x in open(os.environ['L']+'/pool_arg.txt')]
LT=os.environ['LT']; o=os.environ['L']+'/poolcmp/v'
for bn,b in B.items():
  for jn,j in J.items():
    if jn=='inhead': continue
    open(p,'w').write(j(S0[:i]+b+S0[e:]))
    subprocess.run('rm -f $L/poolcmp/*.new.obj*',shell=True)
    r=subprocess.run(['python3',os.environ['L']+'/tools/fnsame.py',os.environ['L']+'/poolcmp']+[a for a in A if a[5:8] in('600','720','790')],capture_output=True,text=True).stdout
    print(bn,jn,[l for l in r.split('\n') if 'SAME' in l or 'DIFF' in l],flush=True)
open(p,'w').write(S0)
