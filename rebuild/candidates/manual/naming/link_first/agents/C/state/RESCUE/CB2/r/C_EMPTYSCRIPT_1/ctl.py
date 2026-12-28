# ctl.py : one error in the function at a time (in the class text of the header of the trial tree); the row's test must fail
import os,subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad'; O=S+'/lanes/CB2/r/C_EMPTYSCRIPT_1/'; H=S+'/wt_cb2_h/rebuild/include/engine/CPersonalScript_EmptyScript.h'; T=open(O+'inc/engine/CPersonalScript_EmptyScript.h').read()
T1='if (IsActiveThreadTerminating()) return _Fail_Val.Return();'
C=[('00ef4320','CMeanBandit',[('BoundHands(Me, true)','BoundHands(Me, false)',1),('!Game.IsHeroNaked()','Game.IsHeroNaked()',1),('while (Game.IsHeroNaked())','while (!Game.IsHeroNaked())',1),('Me, 0.0f','Me, 1.0f',1),
 ('StealableItems(Me, true)','StealableItems(Me, false)',1),('Game.ResetStealStealableItems(Me);\n','\n',1),('Game.ResetCombatNearbyBreakOffRange(Me);','',1),('for (;; Game.NewScriptFrame())','for (;;)',1),
 ('SetPredicate(CIsThingAlive(Me));','SetPredicate(CIsThingAlive(Me)); SetPredicate(CIsThingAlive(Me));',1),('BoundHands(Me, false);','BoundHands(Me, false); Game.NewScriptFrame();',1),(T1,'',2),(T1,'',4),(T1,'',6)]),
('00ef87d0','CUndeadFellow',[('"Marker4"','"Marker5"',1),('CIsThingAlive(marker4) && CIsThingAlive(marker5)','CIsThingAlive(marker5) && CIsThingAlive(marker4)',1),('if (object.IsValid()) object.Release();','',1),('(EScriptAIPriority)4','(EScriptAIPriority)3',1),
 ('MoveToThing(marker4','MoveToThing(marker5',1),('ChangeAlpha, Me)','ChangeAlpha, marker4)',1),(T1,'',1),(T1,'',2),(T1,'',3),('"ParentClass."','"Parent."',1),('true, true, false, true);\n            Game','true, true, true, true);\n            Game',1),('while (!IsActiveThreadTerminating()) {','for (;;) {',1)]),
('00ef5cb0','CLookAtMe1',[('"WalkToHere"','"TriggerCrate"',1),('"TriggerCrate"','"WalkToHere"',1),('"OBJECT_HERO_NO_HAT"','"OBJECT_HERO_HAT"',1),('CIsThingAlive(Me) && CIsThingAlive(walkTo)','CIsThingAlive(walkTo) && CIsThingAlive(Me)',1),('!Me.MsgIsUsedBy','Me.MsgIsUsedBy',1),
 ('Game.NewScriptFrame();','',3),('Game.NewScriptFrame();','',4),(('do { %s } while (0);'%T1),'',2),('do { %s } while (0);'%T1.replace(' return',' return'),'',1),('do { %s } while (0);'%T1,'',3),('CScriptThing crate = ','CScriptThing crate(Me); //',1)])]
import sys
if len(sys.argv)>1: C=[(a,c,[l for n,l in enumerate(L) if '%s.%d'%(a[-4:],n) in sys.argv[1:] or a in sys.argv[1:]]) for a,c,L in C]
bad=n=0
for ad,c,L in C:
    i=T.rindex('class CPersonalScript_EmptyScript::%s : public'%c); j=T.index('\n};\n',i); b=T[i:j]; m=b.index('virtual void Main()\n')
    for x,y,k in L:
        a,z=b[:m],b[m:]
        if k==0: print(ad,'skip'); continue
        p=-1
        for _ in range(k): p=z.find(x,p+1)
        if p<0: print('NOT FOUND',ad,x[:50],k); bad+=1; continue
        open(H,'w').write(T[:i]+a+z[:p]+y+z[p+len(x):]+T[j:]); q=subprocess.run(['python3',S+'/lanes/CB2/tools/tst.py','x',ad],capture_output=True,text=True).stdout
        r=re.search(ad+r' (\w+)',q); r=r and r[1]; n+=1; ob=re.search(r"stdout ['\"](.{0,90})",q); ok=r=='FAIL' ; bad+=not ok; print(ad,'caught' if ok else 'NOT CAUGHT (%s)'%r,'|',x[:44].replace('\n',' '),k,'|',(ob and ob[1] or '')[:80],flush=True)
open(H,'w').write(T); print('CONTROLS',n,'bad',bad)
