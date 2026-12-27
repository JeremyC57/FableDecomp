import re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; T=S+'wt_cb2_g/'
FAM='ApprenticeHero WorkInWarehouse MinionReactToCrime DeedReactionRoot CarryCrateAndFollow WhisperRetreat HoverWanderAroundThing HoverHornetQueen SummonerLightningAttack SummonerCharge Guildmaster WhisperPotionCombat'.split()
self_={}
for l in open(T+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: self_[q[0]]=q[1]
bind={}
for l in open(T+'rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bind.setdefault(q[1].lower().replace('0x',''),[]).append(q[0]); bind.setdefault(q[0].lower().replace('0x',''),[]).append(q[1])
slot={}
for l in open(L+'tt/rttivt.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[2].isdigit(): slot.setdefault(q[0],{})[int(q[2])]=(q[3],q[1])
LA=[l.rstrip('\n').split('\t') for l in open(L+'r/AIS/LIST_A.tsv')]
have=set(os.listdir(L+'r/C_AISTATE_3/e')+os.listdir(L+'r/C_AISTATE_4/e'))
clean=[]
for q in LA:
    if q[0]+'.cpp' not in have or q[5]=='-': continue
    c=q[1]; f=c[14:]
    if f in FAM: continue
    h=slot.get(c,{}).get(0,('?','?')); nm=self_.get(h[0],'no row'); w='??_G%s@@UAEPAXI@Z'%c
    clean.append((q[0],q[5],h[0],h[1],'ok' if nm==w else nm,f))
if __name__=='__main__':
    for x in clean: print(*x)
    print('clean',len(clean),'slot0 ok',sum(x[4]=='ok' for x in clean))
