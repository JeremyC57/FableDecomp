# bd3f.py: C_BASEDTOR_2: for each deleting-destructor row whose text calls 0x0099A300 under a made-up name: landed rows whose object holds the class's own ??_G; that copy against Fable.exe at the row's address
import os,sys,re,subprocess,glob
L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
AD.update({'??1CBaseClassNonCopyable@@MAE@XZ':0x99a300,'??3@YAXPAX@Z':0xbfe9bc})
for l in open('rebuild/oracles/self_symbols.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[0]): AD.setdefault(f[1],int(f[0],16))
C={'004016b0':'CDiskFileWin32','007185b0':'CActionBase','00718630':'CActionTurnToFacePosition','007190c0':'CActionTalkedTo','007190f0':'CActionDoCreatureAction','00719150':'CActionPickUpGenericBox','00719cb0':'CActionFireProjectileWeapon','007e7e40':'CActionMoveTo','00905070':'CActionPlayAnimation','009050a0':'CActionPlayCombatAnimation','009050d0':'CActionWait','009050f0':'CActionStopScripting','00905110':'CActionDropGenericBox','00905470':'CActionWaitForThingToFinishPerformingTasks','009054a0':'CActionFollowCreature','009e7bd0':'CSymbolMap','00a46420':'C3DSkeletalMorphParameter','00ab3550':'C3DAnimationBuilder','00b98560':'CEngineSceneMap','00bb1760':'CEngineSubPrimitive2DSprite','00bb6cc0':'CEnginePrimitiveManagerWeatherMask','00bbd480':'CEngineSubPrimitiveParticleGroup','00b0f3a0':'CRandomAcceleration','00b4b6c0':'CEnginePrimitiveManager2DParticleGroup','00b8b600':'CEnginePrimitiveRenderUtil','00bb1df0':'CParticleSimulationRenderData','00af2360':'CParticleUpdateParamCallback'}
files={a:e['Source'] for a,e in ent.items()}
for a,c in C.items():
    cand=[b for b,s in files.items() if b!=a and re.search(rf'{c}(_|unsigned)',os.path.basename(s)) and re.search(rf'_[~]?{c}_{b}',os.path.basename(s))]
    print('==',a,c,'candidates',cand)
    for b in cand[:5]:
        o=f'{L}/nv/f_{b}.obj'; f=(ent[b].get('CompilerFlags') or '').split()
        if not os.path.exists(o): subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+files[b],o]+f,capture_output=True)
        if not os.path.exists(o): print('  ',b,'no object'); continue
        try: n=g(o)
        except Exception as e: print('  ',b,'read',e); continue
        k=[x for x in n if re.match(rf'\?\?_G(\?\$)?{c}@',x)]; sl=[x for x in n if x.startswith('??_7') and c+'@' in x]
        lf=re.search(r'// Leaf: *(\S+)',open('rebuild/src/compiled/'+files[b],encoding='latin-1').read())
        print('  ',b,(lf.group(1) if lf else '-')[:70],[(x,exe(n[x],int(a,16))[:150]) for x in k] or 'no ??_G',f)
