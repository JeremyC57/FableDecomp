"""measured.py : the numbers of the README that come from objects. Compiles, at the landed head, (1) the ten rows before the kit, (2) 0x006B42F0 as the kit has it, (3) every landed file whose
text constructs, destroys, derives from, makes with new or holds by value one of the eight classes, or names RenderUpdate; lists the strong functions and every copy of the nine functions.
The files of a row with compiler flags are compiled with them. Run: . e.sh; PYTHONPATH=$KEEP python3 measured.py"""
import os,re,sys,subprocess; W=os.environ['W'].rstrip('/')+'/'; L=os.environ['L']; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs
O='origin/FullDecomp'; D=L+'/kit_CLEAN/ms/'; os.makedirs(D,exist_ok=True); git=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True).stdout
CL={'00b2f6e0':'CEngineSurfaceCompositionManager','00412b00':'CUserProfileManager','009e16e0':'CRenderManager2D','004942a2':'CSubtitleRenderer','00a555c0':'C3DAnimation2','00732690':'CTCSpotLight','007dfaf0':'CTCWallMountEffects','007e24d0':'CTCFishingRod'}
NM={a:('??1%s@@UAE@XZ' if a in('007dfaf0','007e24d0') else '??_G%s@@UAEPAXI@Z')%c for a,c in CL.items()}; cat=git('show',O+':rebuild/build_candidates.ps1')
def comp(path,text,tag):
    a=path[-12:-4]; i=cat.index("Address = '%s'"%a); e=cat[i:cat.index('\n    }',i)]; m=re.search(r"CompilerFlags = (.*)",e); fl=re.findall(r"'([^']*)'",m[1]) if m else []
    fl=[x for f in fl for x in f.split()]; c=D+tag+'.cpp'; o=D+tag+'.obj'; open(c,'w').write(text); os.path.exists(o) and os.remove(o)
    subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o]+fl,cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True); return (funcs(o) if os.path.exists(o) else None),fl
ALL={p[-12:-4]:p for p in git('ls-tree','-r','--name-only',O,'rebuild/src/compiled').split() if p.endswith('.cpp')}
print('head',git('rev-parse',O).strip()[:10]); print('1. the ten rows before the kit')
for a in sorted(list(CL)+['01229390','006b42f0']):
    F,_=comp(ALL[a],git('show',O+':'+ALL[a]),a); print(' ',a,len(F),'functions, strong:',', '.join('%s %d bytes'%(k,len(v[1])) for k,v in F.items() if v[0]==1))
R=[k for k in F if 0]; F,_=comp(ALL['006b42f0'],git('show',O+':'+ALL['006b42f0']),'rb'); N=open(L+'/kit_C_CLEAN_1/st/'+ALL['006b42f0']).read(); G,_=comp(ALL['006b42f0'],N,'ra')
print('2. 0x006B42F0 before and with the kit'); X='?RenderUpdate@CEnvironment@@QAEXM@Z'
for t,Q in(('before',F),('with the kit',G)): print('  %s: %d functions, RenderUpdate %s, resize(n, x): %s'%(t,len(Q),'equal' if not Z7.eq(Q[X][1],Q[X][2],0x6b42f0) else 'DIFFERENT',[(len(v[1]),'equal' if not Z7.eq(v[1],v[2],0x6b6d90) else 'different') for k,v in Q.items() if k.startswith('?resize@') and 'IABU' in k] or 'none'))
print('3. copies of the eight destructor functions in other landed files'); S=set()
for a,c in CL.items(): S|={p.split(':',1)[1][-12:-4] for p in git('grep','-lE',r'%s::~?%s\(|new +%s\b|public +%s\b|[^A-Za-z0-9_:]%s +[A-Za-z_0-9]+(;|\(|\[)'%((c,)*5),O,'--','rebuild/src/compiled').split()}
n=bad=0
for a in sorted(S-set(CL)):
    F,fl=comp(ALL[a],git('show',O+':'+ALL[a]),'t'); n+=1
    if F is None: print('  ',a,'DID NOT COMPILE',fl); bad+=1; continue
    for h,x in NM.items():
        if x in F: print('  ',a,x,'selection',F[x][0],len(F[x][1]),'bytes','equal to 0x'+h.upper() if not Z7.eq(F[x][1],F[x][2],int(h,16)) else 'DIFFERENT from 0x'+h.upper())
print(n,'files read,',bad,'did not compile')
