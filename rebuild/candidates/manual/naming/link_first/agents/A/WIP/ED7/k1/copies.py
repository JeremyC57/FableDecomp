"""copies.py : every copy of a function under one of the kit's new (and old) names in the landed rows of cand.txt, compiled at the head of the worktree, compared with the address the name has after the kit. -> copies.txt"""
import os,re,sys,subprocess; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']; import copies7 as Z7; from lib7 import funcs,cat,flags
W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_NAMES2_1/'; C=cat()
H={'?ReleaseData@CGraphicFrame@@AAEXXZ':'0041c150','??4CGraphicFrame@@QAEABV0@ABV0@@Z':'0041c0e0','??4CGraphicFrame@@QAEAAV0@ABV0@@Z':'0041c0e0','?GetFrame@CGraphicInfoFrame@@QBE_NAAVCGraphicFrame@@KK@Z':'0041c260','?GetFrame@CGraphicInfoFrame@@QAE_NAAVCGraphicFrame@@KK@Z':'0041c260',
'??$_Destroy@VCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@@Z':'00b2eec0','??$_Destroy@VCGraphicFrame@@@std@@YAXPAVCGraphicFrame@@@Z':'00b2eec0','?UnInitialise@CGraphicFrame@@QAEXXZ':'00a00b90','?SetString@CCharString@@IAEXPBDJ@Z':'009a0880','?SetString@CCharString@@QAEXPBDJ@Z':'009a0880','?SetAsSubString@CCharString@@QAEXPBDJ@Z':'0099ef40',
'??$?0VCThing@@@?$CIntelligentPointer@VCThing@@@@QAE@AAV0@@Z':'006a2ba0','??$?0VCThingAICreature@@@?$CIntelligentPointer@VCThingAICreature@@@@QAE@AAV0@@Z':'006d4d10','??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z':'004a9730','??0?$CIntelligentPointer@VCThingAICreature@@@@QAE@ABV0@@Z':'0050f410',
'??0CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ':'00a2d050','??1CLinearSpline@NBBBMaths@@QAE@XZ':'007f3de0','??1DatagrammPacket@LHNetworkLib@@QAE@XZ':'0090ba20','?push_back@?$CArray@VCLipSyncPhoneme@@@@QAEXABVCLipSyncPhoneme@@@Z':'00a4ab10','?ToC2DVectorI@C2DVector@@QBE?AUC2DVectorI@@XZ':'00c46ed0',
'?ToC2DCoordI@C2DVector@@QBE?AVC2DCoordI@@XZ':'00405f40'}
for t,a in (('CFrontEndDef','0042fc66'),('CMeleeCombatAbilityDef','00655230'),('CScriptDef','00cd23da')): H['?Reset@?$CDefPointer@$$CBV%s@@@@QAEXPBV%s@@@Z'%(t,t)]=a
R=[l.split()[0] for l in open(K+'cand.txt') if l.split()[1:]!=['Reset']]+['0042ebb6','00cbeeb0']; done={}
O=K+'copies.txt'
if os.path.exists(O): done={l.split('\t')[0] for l in open(O)}
out=open(O,'a')
for a in R:
    if a in done: continue
    o=K+'cp.obj'
    if os.path.exists(o): os.remove(o)
    subprocess.run(['timeout','200','nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+C[a]['Source'],o]+flags(a),cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
    if not os.path.exists(o): print(a,'NO OBJECT',sep='\t',file=out,flush=True); continue
    F=funcs(o); n=0
    for s in F:
        if s in H and a!=H[s]:
            e=Z7.eq(F[s][1],F[s][2],int(H[s],16)); use=sum(x==s for k in F for _,_,x in F[k][2]); n+=1; print(a,'pick-any' if F[s][0]==2 else 'strong',H[s],'DIFFERS '+str(e) if e else 'equal',len(F[s][1]),'used %d'%use,s,sep='\t',file=out,flush=True)
        elif s in H: n+=1; print(a,'pick-any' if F[s][0]==2 else 'strong',H[s],'own',len(F[s][1]),'-',s,sep='\t',file=out,flush=True)
    if not n: print(a,'none',sep='\t',file=out,flush=True)
print('#done',file=out,flush=True)
