"""var2.py : wrong variants of 0057df85, compiled with the catalog's flags, against its test"""
import os,sys,subprocess,glob
K=os.path.dirname(os.path.abspath(__file__)); src=glob.glob(K+'/st/rebuild/src/compiled/00/57/*_0057df85.cpp')[0]; t=open(src,encoding='latin1').read(); rel=src.split('/st/')[1]
V=[('none','',''),('marker turned round','if (PeekThing','if (!PeekThing'),('hero need not be alive at a marker','if(IS_THING_ALIVE(&GetParentThing())) {','{'),('mini map flag not set','GetWorld().SetToDisplayMiniMapOnRegionLoad(true);',';'),
('X twice','GetPos().Y','GetPos().X'),('another event','game_event(0x2c)','game_event(0x2d)'),('flag true','AddUBYTE(false)','AddUBYTE(true)'),('region 0 taken','region_number > 0','region_number >= 0'),('open fine ignored','fine == 0 && ',''),
('current region counts too',' && i->first != current_region',''),('last instead of latest exit','LastTimeExited) > best','LastTimeExited) != 0'),('exit time of the best not kept','            best = exited;\n',''),('data of the best not kept','            best_data = i->second;\n',''),
('dead hero moved','best!=0 && IS_THING_ALIVE(&GetParentThing())','best!=0'),('Z left out of the place','best_data.EntrancePosZ);\n    long','0);\n    long'),('angle of the entrance is its X','AddFloat(best_data.EntranceAngle)','AddFloat(best_data.EntrancePosX)'),('event not sent','        GetWorld().HandleMoveHeroToRegionGameEvent(game_event);\n','')]
out=[]
for n,(name,x,y) in enumerate(V):
    assert x in t,name; d=K+'/var2/%d'%n; os.makedirs(os.path.dirname(d+'/'+rel),exist_ok=True); open(d+'/'+rel,'w',encoding='latin1').write(t.replace(x,y,1) if x else t)
    c=subprocess.run(['python3',K+'/comp2.py',d,d+'/on','0057df85'],capture_output=True,text=True); q=subprocess.run(['python3',K+'/rt.py',K,'0057df85=%s/on/0057df85.obj'%d],capture_output=True,text=True,cwd=K).stdout.split('\n')[0].split()
    out.append('0057df85\t%s\t%s'%(name,q[1] if len(q)>1 else 'NO RESULT')); print(out[-1] if 'compiled' in c.stdout else 'COMPILE '+c.stdout[-200:],flush=True)
open(K+'/variants2.tsv','w').write('\n'.join(out)+'\n')
