import sys
T=sys.argv[1]
L=open(T).read().split('\n'); out=[]; done=[]
for l in L:
    f=l.split('\t')
    if len(f)>=3 and f[0]=='N1_E1A' and f[1]=='0x00433D19' and f[2]=='thin-row callee self first: identity': done.append('strike E1A 0x00433D19'); continue
    if len(f)>=3 and f[0]=='nf304' and f[1]=='0x004B3A20' and f[2]=='port': done.append('strike nf304 0x004B3A20'); continue
    if len(f)>=2 and f[0]=='nf386' and f[1]=='0x004B3A20': done.append('strike nf386 0x004B3A20'); continue
    if len(f)>=3 and f[0]=='nf294' and f[1]=='0x004b73a0' and 'nested-class port' in f[2]: done.append('strike nf294 0x004b73a0'); continue
    if len(f)>=4 and f[0]=='plan3_S1_QM2' and f[1]=='0x004AFDD0':
        f[3]=f[3].replace('(lane copy $S/p4b/qm2/dropped/)','(kit copy rebuild/candidates/manual/pending/2026-12-15_plan3/S1_QM2/logs/dropped_004afdd0/)'); done.append('reword QM2 path'); l='\t'.join(f)
    if len(f)>=4 and f[0]=='N1_E1A' and f[2]=='thin-row callee self first: no callee row' and f[1].startswith('0x006F5120'):
        f[1]='0x00A0A8A0 0x00AA4A20 0x00AA7440 0x00ABEEB0 0x00AC69D0 0x00AA4150 0x00BB6710 0x00BA80F0'
        f[3]=('E1 thin rows held (PLAN3 E1, kit N1_E1A MAP_NO_HOME.tsv; re-screened in P4A_E1R2 with the destructor unit as parent, 2026-12-16; '
              '0x006F5120 0x00A6B590 0x00B98A10 landed in P4A_E1R2, 0x00A46420 went to agent B as a counted-pointer callee 0x00A45D20). Causes now: '
              'the destructor unit emits no ??_G (NOLEAF) for 0x00AA7440 0x00ABEEB0 0x00AC69D0 0x00BA80F0; the parent object carries NEQ copies or reached stops for 0x00AA4150 0x00BB6710; '
              'a multiple-inheritance vftable vtgate2 cannot read for 0x00A0A8A0; 0x00AA4A20 is the action-family shape (T3 n1_e1sp). Each needs its emitter or parent fixed first.')
        done.append('reword E1A no callee row'); l='\t'.join(f)
    out.append(l)
open(T,'w').write('\n'.join(out)); print(len(done),done)
