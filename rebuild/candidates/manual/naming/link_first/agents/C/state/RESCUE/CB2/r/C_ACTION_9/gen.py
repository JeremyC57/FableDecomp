import sys,subprocess; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
from virt import virt
K=Kit('C_ACTION_9','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CThing.h engine/CCreatureActionBase.h')
B='CCreatureActionBase'; AN='CCREATUREACTIONBASE_ANIMCTOR '; C=' {U}_CONSTRUCTORS'
FN={}
for b in open(K.A+'fn.txt').read().split('===== ')[1:]:
    a=b[:8]; m=re.search(r'(?m)^(\w+)::\1\(',b)
    if m: FN[a]=(m[1],b[m.start():].rstrip()+'\n')
def vl(c): return ''.join('    virtual %s;%s\n'%(v[1],'' if v[3]!='F' else '   // FableWin.pdb only') for v in sorted(virt(c),key=lambda v:v[1]))
def body(a,*sub):
    c,t=FN[a]; t=re.sub(r'\*(?:GetRandomLoadedAnim|GetRandomLoadedAnimation|GetTableAnimation|GetAnimationEntry)\(&owner, ','GetRandomAnimFromName(owner, ',t).replace('GetAnimationFromName(&owner, ','GetRandomAnimFromName(owner, ')
    t=t.replace('(CThingCreatureBase&)owner','owner').replace('*(CThingCreatureBase*)&creature','creature').replace('(CThing*)&thing','&thing')
    for o,n in sub: assert o in t,(a,o); t=t.replace(o,n)
    return re.sub(r'\b%s\b'%c,'@',t)
def sig(a): return re.sub(r'\s*\n\s*',' ',re.match(r'\w+::\w+\((.*?)\)\s*:',FN[a][1],re.S)[1])
def dec(a): return '%s(%s);   // 0x%s'%(FN[a][0],sig(a),a.upper())
AI=dict(i0=['fable_string.h','stlport/fable_containers.h','engine/CThingAICreature.h','engine/CThing.h','engine/CCreatureActionBase.h'])
def row(a,sw,sub=(),**k): K.put(a,FN[a][0],AN+sw,body(a,*sub),**k)
def new(n,size,tab,rows,mem,inc=(),pre=''):
    c=X+n; K.new(c,B,B,'public:\n'+''.join('    %s\n'%dec(a) for a in rows)+vl(c)+'protected:\n'+mem,size,tab,'70','',inc,pre)
new('AlertAllNearbyToThing','0xb0','012736a4',['00842370'],'    long Radius;                      // +0xa8\n    const CThing* Thing;              // +0xac\n',pre='class CThingAICreature;\n')
row('00842370','CTHINGAICREATURE',**AI)
new('FireMissileTest','0xb4','01285544',['008d5200','008d5280'],'    CIntelligentPointer<const CThing> PTarget;    // +0xa8\n    long GlobalIndex;                             // +0xb0\n',['CIntelligentPointer'])
row('008d5200',''); row('008d5280','')
new('BeStunned','0xac','01276e24',['00865940'],'    bool Flip;    // +0xa8\n'); row('00865940','',[('m_stunnedByHero','Flip')])
P='CCREATUREACTION_PLAYANIMATION CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR'
row('008424f0',P); row('00842570',P)
I='{U}_IMPLICIT_DTOR'
row('00842740',I,[('Stage(0)','Stage(STAGE_INTO)')]); row('008427e0','CMAINGAMECOMPONENT CWORLD '+I,inc=['CMainGameComponent','CWorld']); row('008428b0',I); row('00842960',I,[('Stage(2)','Stage(STAGE_OUT_OF)')])
row('00842c70',''); row('00945410','')
K.edit(X+'Drink',[dec('00843510')]); row('00843510','CREATURE_ACTION_COPY_LIFETIME'+C)
K.edit(X+'DowseFire',[dec('00843790')]); row('00843790','CTHINGAICREATURE {U}_VIRTUAL_MODEL CREATURE_ACTION_COPY_LIFETIME'+C,**AI)
SP=[('AnimationName()','CCharString("%s", -1)'),('SoundName()','CCharString("DEATH", -1)')]
row('0087e7a0','{U}_VIRTUAL_MODEL STABTHING_PASS29',[(o,n%'STABBED_TO_DEAD' if '%s' in n else n) for o,n in SP])
row('008ed650','{U} ACTION_DIE_CLONE_PASS33 {U}_RTTI_DECLS',[(o,n%'STANDARD_DIE' if '%s' in n else n) for o,n in SP]+[('Violent','Flip')])
c=X+'PickUpGoods'; K.edit(c,[dec('00916590')]); h=K.have(c); o=re.search(r'^    unsigned char PThingToPickUp\[0x8\];.*\n',h,re.M)[0]
K.write(c,h.replace(o,'#ifdef %s%s_TYPED_MEMBERS\n    CIntelligentPointer<CThing> PThingToPickUp;              // +0xa8\n#else\n%s#endif\n'%(R,c.upper(),o),1)); row('00916590','{U}_VIRTUAL_MODEL {U}_TYPED_MEMBERS'+C)
K.end(); os.system("python3 %stools/pin.py %sinc/engine/*.h | tail -1"%(L,K.A))
