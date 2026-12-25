"""mut.py: a deliberate error in a COPY of a row (d6/mut/<n>_ROW/ROW.cpp, never d6/src): compiled as the row, linked with the row's test; the test must fail"""
import os,sys,subprocess,re
S='$S'; L=S+'/lanes/CD2'; W=L+'/d6/t'; LT=os.environ['LT']; os.chdir(W); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP; ent=CP.catalog('.')
M=[('004e30e7','a member gets another value','ExplosionLifeTimer(-1)','ExplosionLifeTimer(0)'),
('00606d20','a flag gets another value','FirstTimeCheckingCurrentRegion(true)','FirstTimeCheckingCurrentRegion(false)'),
('004d812a','a member is not set','    : CTCDriverBase(thing), CutInto(false), CutOutOf(false), ','    : CTCDriverBase(thing), CutInto(false), '),
('007e88f0','a condition is turned round','if (!context.IsSaving())','if (context.IsSaving())'),
('0075d9a0','two tests are swapped','ExitPoint && inside','StartPoint && inside'),
('005d9bf0','the wrong object gives the UID','uid = PInventory->GetParentThing().GetUniqueID()','uid = 7'),
('00606f80','the flag is read the other way','if (!InventoryScreen)','if (InventoryScreen)'),
('00784bd0','one opinion source too few is cleared','HeroOpinionSourcesPushed > 0','HeroOpinionSourcesPushed > 1'),
('00778fa0','a callee gets another argument','CUTSCENE_BEHAVIOUR_NOT_PAUSED','(ECutsceneBehaviour)0')]
for k,(r,w,a,b) in enumerate(M):
    d=f'{L}/d6/mut/{k}_{r}/'; os.makedirs(d,exist_ok=True); t=open(f'{L}/d6/src/{r}.cpp',encoding='utf-8').read(); assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b); open(d+r+'.cpp','w').write(t)
    c=d+r+'.x.cpp'; o=d+r+'.obj'; open(c,'w').write(t.replace('"../src/','"'+W+'/rebuild/src/'))
    if os.path.exists(o): os.remove(o)
    e=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',c,o]+(ent[r].get('CompilerFlags') or '').split(),capture_output=True,text=True); os.remove(c)
    if not os.path.exists(o): print(k,r,'NO OBJECT',(e.stdout+e.stderr)[-400:]); continue
    q=subprocess.run(['bash',L+'/d6/rt.sh',r],capture_output=True,text=True,env=dict(os.environ,OD=d,TSRC=d,TD=L+'/d6/tests')); print(k,r,w+':',(q.stdout+q.stderr[-300:]).strip()[:330].replace('\n',' | '),flush=True)
