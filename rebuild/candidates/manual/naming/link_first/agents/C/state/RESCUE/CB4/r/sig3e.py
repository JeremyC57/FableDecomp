import subprocess,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def get(r):
    f=subprocess.run('git ls-files "rebuild/src/compiled/*_%s.cpp"'%r,shell=True,capture_output=True,text=True).stdout.strip()
    return subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True,errors='surrogateescape').stdout
def ed(r,out,*prs,src=None):
    t=open(src,errors='surrogateescape').read() if src else get(r)
    for a,b in prs: assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
    open(out,'w',errors='surrogateescape').write(t)
I=L+'in/C_SIG_3/src/'
ed('0097fa00',I+'0097fa00.cpp',('CCreatureAction_PlayAnimation(CThingAICreature* creature, CAnimationEntry* animation,','CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CAnimationEntry& animation,'),('CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair()','CCreatureAction_PlayAnimation(*GetCreature(), *animation, CSoundPair()'),('class CAnimationEntry;\n','class CAnimationEntry;\n'),('class CThingAICreature : public CThing { public:\n    CAnimationEntry* GetRandomLoadedAnimFromName(const CCharString& name, bool b);   // 0x00662FA0\n','class CThingCreatureBase : public CThing { public:\n    const CAnimationEntry* GetRandomLoadedAnimFromName(const CCharString& name, bool b) const;   // 0x00662FA0\n};\nclass CThingAICreature : public CThingCreatureBase { public:\n'),('        CAnimationEntry* animation;\n','        const CAnimationEntry* animation;\n'))
