# mkais3.py: second round on the AI-state drafts (nv/ais2) after the first trial: inline ~HoverMovementBase, missing virtual lists of the Hover classes, destructors Fable.exe calls out of line, GazeAtHome's state at the end
import os,re,subprocess
L=os.environ['L']; D=L+'/nv/ais2/'
def lst(c):
    o=[];acc=None
    for l in subprocess.run(['python3',L+'/tools/clsrec.py',c],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'\s+(publ|prot|priv) (virtual  |intro \d+)( art)? *(.*)$',l)
        if not m or m[3]: continue
        a={'publ':'public','prot':'protected','priv':'private'}[m[1]]
        if a!=acc: o.append(a+':'); acc=a
        o.append('    virtual '+m[4].strip()+';')
    return '    // the virtual functions this class declares (FableWin.pdb, one PDB)\n'+'\n'.join(o)+'\n'
ch=[]
for f in sorted(os.listdir(D)):
    r=f[:8]; t=t0=open(D+f,newline='').read()
    t=t.replace('    virtual ~CAIStateGroup_HoverMovementBase();\n','    virtual ~CAIStateGroup_HoverMovementBase() {}   // declared in the class (FableWin.pdb), inline and empty in Fable.exe: 0x008FE105 stores this class table, then calls the base destructor\n')
    for c in ('HoverAttack','HoverKeepInArea','HoverHornetQueenTakeDamage','HoverWander','HoverWanderAroundThing','HoverAttackUnlessTargetIsFleeing','HoverAttackArea'):
        m=re.search(r'class CAIStateGroup_%s : public [^\n]*\n'%c,t)
        if m and 'virtual' not in t[m.end():t.index('\n};',m.end())]: t=t[:m.end()]+lst('CAIStateGroup_'+c)+t[m.end():]
    for c,a in (('SummonerLightningAttack','0x00902EEF'),('SummonerCharge','0x00902F49')):
        k='    CAIStateGroup_%s();\n'%c
        if '~CAIStateGroup_%s('%c not in t and k in t: t=t.replace(k,'    virtual ~CAIStateGroup_%s();   // %s; Fable.exe calls it out of line from the deleting destructor\n'%(c,a)+k,1)
    if t!=t0: open(D+f,'w',newline='').write(t); ch.append(r)
print(len(ch),' '.join(ch))
