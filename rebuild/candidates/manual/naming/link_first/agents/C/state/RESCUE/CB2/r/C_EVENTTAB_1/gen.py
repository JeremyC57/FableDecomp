import re,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; T=S+'wt_cb2_h/'; R=L+'r/C_EVENTTAB_1/'
ss={l.split('\t')[0]:l.split('\t')[1] for l in open(T+'rebuild/oracles/self_symbols.tsv') if '\t' in l}
sl={}; tab={}
for l in open(L+'tt/rttivt.tsv'):
    p=l.rstrip('\n').split('\t')
    if 'CActionEvent' in p[0]: sl[p[3]]=(p[1],p[2]); tab[p[0].split('::')[1]]=p[1]
hook={'TriggerParticle':'PARTICLE','CameraShake':'RUMBLE','Sound':'SOUND','Shot':'SHOT','Explosion':'EXPLOSION','AddObject':'CARRYTHINGADD','RemoveObject':'CARRYTHINGREMOVE'}
A='(long activationFrame, CThingCreatureBase& thing, CGameCameraManager& camera)'
hand=[];rows=[];HC=[]
for l in open(R+'list.txt'):
    a,x=l.rstrip('\n').split(' ',1)
    o=subprocess.run(['python3',L+'tools/eqretail.py',R+'e/006932b0.obj',a,x],capture_output=True,text=True,cwd=T).stdout
    m=re.search(r'(?m)^(\S+) (\d+) EQ',o); assert m,(a,o[:200]); leaf,sz=m[1],m[2]
    if leaf.startswith('?Alloc'): leaf=leaf.split('@@UBE')[0]+'@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z'
    c=re.search(r'(CActionEvent\w+?)@',leaf)[1]; base=c=='CActionEventBase'; h=hook.get(c[12:])
    if '??_G' in leaf: d=f"{c}::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor of the members and of CBaseClass (0x0099A2E0), then operator delete for flag bit 0"
    elif 'GetHook' in leaf: d=f'{c}::GetHook() const -- the name by which the animation data calls the event: "{h}"'
    elif 'Alloc' in leaf: d=f'{c}::Alloc{A} const -- a new {c} for an action'
    elif leaf.endswith('XZ'): d=f'{c}::{c}() -- '+('an unfinished event: Finished is cleared' if base else 'the default constructor over the inline base constructor')
    else: d=f'{c}::{c}{A} -- the constructor that Alloc uses'
    where=f'; slot {sl[a][1]} of the class table 0x{sl[a][0].upper()}' if a in sl else f'; it stores the class table 0x{tab[c].upper()}'
    t=f'''// NCreatureAction::{d}
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {sz} bytes{where}.
'''
    if '??_G' in leaf: t+='// Name: the destructor is the compiler\'s in both PDBs; the deleting destructor is written with the class table.\n'
    else:
        who='FableWin.pdb' if '??0' in leaf else 'FableWin.pdb and Ego_r.pdb'
        t+='// Name: %s, in creature_action_base.obj; Dispatch and SetDataFromString of these classes stand in creature_action_events.obj, so this body is in the header.\n'%who
        HC.append((a,leaf,who))
    t+='// Body: in the class, engine/NCreatureActionEvents.h; the row is thin on RegisterActionEventTypes 0x006932B0, whose object writes it.\n#include "../src/compiled/00/69/CCreatureActionBase_RegisterActionEventTypes_006932b0.cpp"\n'
    open(R+'e/'+a+'.cpp','w').write(t); rows.append(a)
    old=ss.get(a) or (re.search(r'(?m)^// Leaf: (\S+)',open(glob.glob(T+f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]).read()) or [0,'NONE'])[1]
    if old!=leaf: hand.append((a,old,leaf,a))
for a in ('00870d70','00871250','008718b0'):
    leaf=re.search(r'(?m)^// Leaf: (\S+)',open(R+'e/'+a+'.cpp').read())[1]
    old=ss.get(a) or re.search(r'(?m)^// Leaf: (\S+)',open(glob.glob(T+f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]).read())[1]; hand.append((a,old,leaf,a))
rows+=['006932b0','00870d70','00870de0','00870c50','00871a10','008718b0','00871250']
open(R+'in.txt','w').write('\n'.join(sorted(rows))+'\n'); open(R+'all.txt','w').write('\n'.join(sorted(rows))+'\n')
open(R+'HAND0.tsv','w').write(''.join('\t'.join(h)+'\n' for h in hand)); open(R+'new_names.tsv','w').write(''.join(h[0]+'\t'+h[2]+'\n' for h in hand))
print(len(rows),len(hand)); print('\n'.join(' '.join(h[:2])[:120] for h in hand))

import os
os.makedirs(L+'extra/C_EVENTTAB_1',exist_ok=True)
with open(L+'extra/C_EVENTTAB_1/HOME_CHANGE.tsv','w') as f:
    f.write('address\tfrom\tto\trule\n')
    for a,leaf,who in sorted(HC):
        k='0x006953C0 to 0x00695760, class by class between the deleting destructors, behind the last ordinary function' if a>'00695000' else '0x006920F0 to 0x006922E0'
        f.write(f'{a}\tNODUPLICATES\tANY\tclass body in the shared header: the seven Dispatch and SetDataFromString of these classes stand in creature_action_events.obj in both PDBs (Fable.exe 0x00870C40 to 0x00871A80), this function in creature_action_base.obj ({who}); order: behind its first user RegisterActionEventTypes in FableWin.pdb, {k} in Fable.exe (home_change.py MAY list, <log entry>)\n')
print(len(HC),'home change lines')
