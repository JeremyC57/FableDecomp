# gen.py : C_ACTION_4, the combat actions of order 2 on the shared headers. Writes e/ROW.cpp, inc/engine (headers with opt-ins), newinc (new headers).
import re,os
A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_4/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h/'
D='(account C, 2026-12-25)'; R='FABLE_RETAIL_'; X='CCreatureAction_'
def show(p): return os.popen('git -C %s show HEAD:%s'%(W,p)).read()
SRC={f[-12:-4]:f for f in os.popen('git -C %s ls-files rebuild/src/compiled'%W).read().split()}
TAB={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tt/act2.tsv'):
    q=l.rstrip('\n').split('\t'); TAB[q[1][4:-5]]=q[0].upper()
def write(c,h,new=0):
    for d in ('inc',)+(('newinc',) if new else ()): open(A+d+'/engine/%s.h'%c,'w').write(h)
def edit(n,base,decl,mem=(),inc='',nopad=0,guard=''):
    """n: class without prefix; base: text of the class line that starts the retail class; decl: declarations behind the switch <CLASS>_CONSTRUCTORS; mem: (first line regex, number of lines, new text)"""
    c=X+n; U=c.upper(); h=show('rebuild/include/engine/%s.h'%c); k=[m for m in re.finditer(r'^class %s ?: ?public %s ?\{.*\n(?:public:\n)?'%(c,base),h,re.M)]; assert k,(c,'class line'); k=k[0]
    note='    // Opt-in %s, off by default: the constructors as in Ego_r.pdb and FableWin.pdb.\n'%D
    pub='' if 'public:' in k[0] else 'public:\n'; tail=h[k.end():]
    if not pub or tail.startswith('public:'): pub='public:\n' if tail.startswith('public:') else ''
    new='#ifdef %s%s_CONSTRUCTORS\n%s'%(R,U,pub)+note+''.join('    '+d+'\n' for d in decl)+'#endif\n'
    if guard: new=new.replace('#ifdef %s%s_CONSTRUCTORS'%(R,U),'#if defined(%s%s_CONSTRUCTORS) && !defined(%s%s)'%(R,U,R,guard),1).replace('the constructors as in','the function as in')
    for rx,nl,tx in mem:
        o=re.search(rx,tail,re.M); assert o,(c,rx); i=o.start(); j=i
        for _ in range(nl): j=tail.index('\n',j)+1
        tail=tail[:i]+'#ifdef %s%s_CONSTRUCTORS\n    %s\n#else\n'%(R,U,tx)+tail[i:j]+'#endif\n'+tail[j:]
    for _,_,tx in mem:      # the offset checks of the flat floats
        v=tx.split()[1][:-1]; o=re.search(r'(^FABLE_STATIC_ASSERT(?:_AT\(\d+, |\()offsetof\(%s, %s_[XYZ]\).*\n)+'%(c,v),tail,re.M)
        if o: tail=tail[:o.start()]+'#ifndef %s%s_CONSTRUCTORS\n'%(R,U)+o[0]+'#endif\n'+tail[o.end():]
    head=h[:k.start()]
    if inc: head+='#ifdef %s%s_CONSTRUCTORS\n%s#endif\n'%(R,U,inc)
    if nopad:              # the padding bytes behind the last member are the compiler's: a copy leaves them out
        o=re.search(r'(^    unsigned char _pad_\w+\[[^\n]*\n)(?=\};)',tail,re.M); assert o,(c,'pad'); tail=tail[:o.start()]+'#ifndef %s%s_CONSTRUCTORS\n'%(R,U)+o[0]+'#endif\n'+tail[o.end():]
        tail=re.sub(r'^FABLE_STATIC_ASSERT\(offsetof\(%s, _pad_\w+\).*\n'%c,lambda m:'#ifndef %s%s_CONSTRUCTORS\n'%(R,U)+m[0]+'#endif\n',tail,flags=re.M)
        head=re.sub(r'#pragma pack\(push, 1\)\n$','#ifdef %s%s_CONSTRUCTORS\n#pragma pack(push, 4)\n#else\n#pragma pack(push, 1)\n#endif\n'%(R,U),head); assert 'push, 4' in head,c
    write(c,head+k[0]+new+tail)
def new(n,base,body,size,note,inc=''):
    c=X+n; U=c.upper()
    write(c,'''#ifndef FABLE_ENGINE_%s_H
#define FABLE_ENGINE_%s_H
// %s %s: the whole class for the rows that define its functions or emit its table.
// Table 0x%s, 81 slots. %s
// Names and order: FableWin.pdb and Ego_r.pdb class records. Layout: CCombatActionBase is 0x114 bytes in Fable.exe (0x12C in Ego_r.pdb).
#include "engine/%s.h"
%sclass CThing; class CThingCreatureBase; class CThingGameObject;
class %s : public %s {
%s};
FABLE_STATIC_ASSERT(sizeof(%s) == %s);
#endif
'''%(U,U,c,D,TAB[c],note,base,inc,c,base,body,c,size),1)
def cc(n): return '%s%s(const %s%s& other);'%(X,n,X,n)
O='CThingCreatureBase& owner'
edit('BlockBase','CCombatActionBase',['CCreatureAction_BlockBase(CThingCreatureBase& creature, CThingCreatureBase& target, long priority, long blowStrength);   // 0x00855AF0',cc('BlockBase')])
edit('BlockRespond','CCreatureAction_BlockBase',['CCreatureAction_BlockRespond(CThingCreatureBase& creature, const C3DVector& hitPos, long blowStrength);   // 0x00855B90',cc('BlockRespond')+'   // 0x00855E80'],[(r'^    float +HitPos_X;',3,'C3DVector HitPos;')])
edit('TrollThrowProjectile','CCombatActionBase',['CCreatureAction_TrollThrowProjectile(CThingCreatureBase& owner, CThingCreatureBase& target, const C3DVector& targetPos);   // 0x008C7390','CCreatureAction_TrollThrowProjectile(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008C7400',cc('TrollThrowProjectile')+'   // 0x008C7D80'])
edit('CastTimeSpell','CCombatActionBase',['CCreatureAction_CastTimeSpell(CThingCreatureBase& owner, bool activate, const CCharString& animation);   // 0x008CDEF0','CCreatureAction_CastTimeSpell(CThingCreatureBase& owner, const CCharString& animation);   // 0x008CDF40'],nopad=1)
edit('BriarRoseShotFarOutof','CCombatActionBase',[cc('BriarRoseShotFarOutof')+'   // 0x008C3D10'])
edit('ScorpionChargeStrike','CCombatActionBase',['CCreatureAction_ScorpionChargeStrike(CThingCreatureBase& owner, CThing& target);   // 0x008C4F50',cc('ScorpionChargeStrike')+'   // 0x008C5E40'],[(r'^    float +StartPos_X;',3,'C3DVector StartPos;')],'#include "engine/C3DVector.h"\n')
edit('NymphTeleportLimboBase','CCombatActionBase',['CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase& owner) : CCombatActionBase(owner, 150, CSoundPair()) { }   // 0x008CA780','CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase& owner, CThingCreatureBase& target) : CCombatActionBase(owner, target, 150, CSoundPair()) { }   // 0x008CA7C0'])
edit('BriarRoseConcentrateInto','CCombatActionBase',[cc('BriarRoseConcentrateInto')+'   // 0x008E8D60'])
edit('DragonFireBlastBase','CCombatActionBase',[cc('DragonFireBlastBase')+'   // 0x00953D60'])
edit('PlayCombatAnimationWithLooking','CCreatureAction_PlayCombatAnimation',['virtual CCreatureActionBase* Clone() const;   // slot 11, 0x008B88A0'],guard='VT_CCREATUREACTION_PLAYCOMBATANIMATIONWITHLOOKING')
edit('DuckAndCover','CCombatActionBase',[cc('DuckAndCover')+'   // 0x00971870'])
edit('JackScream','CCombatActionBase',[cc('JackScream')+'   // 0x009775F0'])
edit('ScorpionPrepareTailPlunge','CCombatActionBase',[cc('ScorpionPrepareTailPlunge')+'   // 0x0097CAB0'])
CL='    virtual CCreatureActionBase* Clone() const;    // slot 11\n'
new('ScreamerDie','CCombatActionBase','''public:
    CCreatureAction_ScreamerDie();                                   // 0x008B9110
    virtual void FinishAction();    // slot 4
%s    virtual void Initialise();    // slot 12
    virtual void FrameUpdate();    // slot 13
#ifdef FABLE_RETAIL_CCREATUREACTION_SCREAMERDIE_CONSTRUCTORS
    CCreatureAction_ScreamerDie(const CCreatureAction_ScreamerDie& other);   // 0x008B9240
#endif
private:
    CIntelligentPointer<CThing> PDieEffect;    // +0x114
'''%CL,'0x11c','Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base\'s.')
new('CastWillReclaimUndeadFollower','CCombatActionBase','''public:
    CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBase& owner, CThingGameObject& follower);   // 0x008BC5E0
    virtual void PerformAction();    // slot 3
%s#ifdef FABLE_RETAIL_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_CONSTRUCTORS
    CCreatureAction_CastWillReclaimUndeadFollower(const CCreatureAction_CastWillReclaimUndeadFollower& other);   // 0x008BE820
#endif
private:
    CIntelligentPointer<CThingGameObject> PUndeadFollower;    // +0x114
'''%CL,'0x11c','Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base\'s.')
new('NymphTeleportIntoLimbo','CCreatureAction_NymphTeleportLimboBase','''public:
    CCreatureAction_NymphTeleportIntoLimbo(CThingCreatureBase& owner);   // 0x008CA800
    virtual void PerformAction();    // slot 3
%s'''%CL,'0x114','Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base\'s.')
new('NymphTeleportOutOfLimbo','CCreatureAction_NymphTeleportLimboBase','''public:
    CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase& owner, const C3DVector* newPos);   // 0x008CA860
%s    virtual void Initialise();    // slot 12
#ifdef FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTOUTOFLIMBO_CONSTRUCTORS
    CCreatureAction_NymphTeleportOutOfLimbo(const CCreatureAction_NymphTeleportOutOfLimbo& other);   // 0x008CAAD0
#endif
private:
    C3DVector NewPos;    // +0x114
'''%CL,'0x120','Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base\'s.','#include "engine/C3DVector.h"\n')
PRE='CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR'.split()
rows=[]
def put(a,n,sw,body,inc=(),leaf=None):
    c=X+n; U=c.upper(); t=show(SRC[a]); hd=[x for x in t.split('\n')]; hd=hd[:next(i for i,x in enumerate(hd) if not x.startswith('//'))]; hd=[x for x in hd if not x.startswith('// Leaf:')]
    if leaf: hd.insert(1,'// Leaf: '+leaf)
    hd.append('// Class %s: the shared headers in place of the local copies; the class table has retail\'s whole list.'%D)
    s=PRE+[x.replace('{U}',U) for x in sw.split()]+[U+'_CONSTRUCTORS']
    I=['fable_string.h','stlport/fable_containers.h','engine/CThingCreatureBase.h','engine/CCreatureActionBase.h','engine/CCombatActionBase.h']+list(inc)+['engine/%s.h'%c]
    open(A+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'+''.join('#define %s%s\n'%(R,x) for x in dict.fromkeys(s))+''.join('#include "%s"\n'%x for x in I)+body.replace('@',c)); rows.append(a)
def copy(a,n,sw,base,mem,inc=()):
    c=X+n; put(a,n,sw+' CINTELLIGENTPOINTER_COPY','@::@(const @& other)\n    : %s(other)\n%s{\n}\n'%(base,''.join('    , %s(other.%s)\n'%(m,m) for m in mem.split())),inc,'??0%s@@QAE@ABV0@@Z'%c)
def clone(a,n,sw,inc=()): put(a,n,sw,'CCreatureActionBase* @::Clone() const\n{\n    return new @(*this);\n}\n',inc,'?Clone@%s%s@@UBEPAVCCreatureActionBase@@XZ'%(X,n))
CB='CCombatActionBase'; ANIM='{\n    {\n        CCharString name("%s", -1);\n        SetCombatAnimation(name);\n    }\n}\n'
BR='CCREATUREACTION_BLOCKBASE_VIRTUAL_MODEL {U}_VIRTUAL_MODEL COMBAT_SETSTRUCK_PASS29 CCREATUREACTION_BLOCKBASE_CONSTRUCTORS'
put('00855b50','BlockRespond',BR,'@::@(CThingCreatureBase& creature, CThingCreatureBase& target, long blowStrength)\n    : CCreatureAction_BlockBase(creature, target, 150, blowStrength)\n    , UseHitPos(false)\n    , FaceTargetAtStart(false)\n{\n}\n')
put('00855b90','BlockRespond',BR,'@::@(CThingCreatureBase& creature, const C3DVector& hitPos, long blowStrength)\n    : CCreatureAction_BlockBase(creature, creature, 150, blowStrength)\n    , UseHitPos(true)\n    , HitPos(hitPos)\n    , FaceTargetAtStart(false)\n{\n}\n')
copy('00855e80','BlockRespond',BR,'CCreatureAction_BlockBase','UseHitPos HitPos FaceTargetAtStart')
put('008c7390','TrollThrowProjectile','{U}','@::@(CThingCreatureBase& owner, CThingCreatureBase& target, const C3DVector& targetPos)\n    : CCombatActionBase(owner, target, 150, CSoundPair())\n{\n    TargetPos = targetPos;\n    UseTargetPos = true;\n}\n')
put('008c7400','TrollThrowProjectile','{U}','@::@(CThingCreatureBase& owner, CThingCreatureBase& target)\n    : CCombatActionBase(owner, target, 150, CSoundPair())\n{\n    TargetPos = target.GetPos();\n    UseTargetPos = false;\n}\n')
copy('008c7d80','TrollThrowProjectile','{U}',CB,'PShot TargetPos UseTargetPos ShotAlpha')
put('008cdef0','CastTimeSpell','{U}_VIRTUAL_MODEL','@::@(CThingCreatureBase& owner, bool activate, const CCharString& animation)\n    : CCombatActionBase(owner, 150, CSoundPair())\n    , Activate(activate)\n{\n    SetCombatAnimation(animation);\n}\n')
put('008cdf40','CastTimeSpell','{U}_VIRTUAL_MODEL','@::@(CThingCreatureBase& owner, const CCharString& animation)\n    : CCombatActionBase(owner, 140, CSoundPair())\n    , Activate(true)\n{\n    SetCombatAnimation(animation);\n}\n')
clone('008cee70','CastTimeSpell','{U}_VIRTUAL_MODEL')
put('008b80e0','PlayCombatAnimationWithLooking','CCREATUREACTION_PLAYCOMBATANIMATION','@::@(CThingCreatureBase& creature, const CCharString& animation, bool flag)\n    : CCreatureAction_PlayCombatAnimation(creature, animation, flag)\n{\n}\n')
clone('008b88a0','PlayCombatAnimationWithLooking','CCREATUREACTION_PLAYCOMBATANIMATION')
put('008b9110','ScreamerDie','','@::@()\n    : CCombatActionBase(250)\n    , PDieEffect(0)\n{\n}\n')
copy('008b9240','ScreamerDie','',CB,'PDieEffect')
put('008bc5e0','CastWillReclaimUndeadFollower','','@::@(CThingCreatureBase& owner, CThingGameObject& follower)\n    : CCombatActionBase(owner, 150, CSoundPair())\n    , PUndeadFollower(&follower)\n'+ANIM%'WILL_CAST_FORCE_SPELL_DELIVER')
copy('008be820','CastWillReclaimUndeadFollower','',CB,'PUndeadFollower')
SW='GetSoundPair(owner, "SWORD_SWING")'
put('008c39a0','BriarRoseShotFarOutof','{U}_CLASS','@::@(CThingCreatureBase& owner, CThingCreatureBase& target)\n    : CCombatActionBase(owner, target, 250, %s)\n{\n    SetCombatAnimation("STRIKE_SHOT_FAR_OUTOF");\n}\n'%SW)
copy('008c3d10','BriarRoseShotFarOutof','{U}_CLASS',CB,'PShot')
put('008c4f50','ScorpionChargeStrike','{U}_VIRTUAL_MODEL','@::@(CThingCreatureBase& owner, CThing& target)\n    : CCombatActionBase(owner, target, 150, %s)\n'%SW+ANIM%'CHARGE_STRIKE')
copy('008c5e40','ScorpionChargeStrike','{U}_VIRTUAL_MODEL',CB,'ChargeDistance StartPos')
LB='CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS'
REF='''namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(CThingCreatureBase& owner%s) { return new @(owner%s); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
'''
put('008ca780','NymphTeleportLimboBase',LB,REF%('',''))
put('008ca7c0','NymphTeleportLimboBase',LB,REF%(', CThingCreatureBase& target',', target'))
put('008ca800','NymphTeleportIntoLimbo',LB,'@::@(CThingCreatureBase& owner)\n    : CCreatureAction_NymphTeleportLimboBase(owner)\n'+ANIM%'TELEPORT_INTO_LIMBO')
clone('008cab70','NymphTeleportIntoLimbo',LB)
put('008ca860','NymphTeleportOutOfLimbo',LB+' C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23','@::@(CThingCreatureBase& owner, const C3DVector* newPos)\n    : CCreatureAction_NymphTeleportLimboBase(owner)\n    , NewPos(newPos ? *newPos : owner.GetPos())\n{\n}\n')
copy('008caad0','NymphTeleportOutOfLimbo',LB,'CCreatureAction_NymphTeleportLimboBase','NewPos')
put('008e8bb0','BriarRoseConcentrateInto','{U}','@::@(CThingCreatureBase& owner, CThingCreatureBase& enemy, bool imposter)\n    : CCombatActionBase(owner, 50, CSoundPair())\n    , Imposter(imposter)\n    , PEnemy(&enemy)\n{\n}\n')
copy('008e8d60','BriarRoseConcentrateInto','{U}',CB,'Imposter PEnemy')
EH=' CENGINEPERSISTENTPRIMITIVEBASE CIVCOUNTEDPOINTER CENGINEPRIMITIVEHANDLE CENGINEPRIMITIVEHANDLE_DTOR'
put('00953630','DragonFireBlastBase','{U}'+EH,'@::@(CThingCreatureBase& owner, CThing& target)\n    : CCombatActionBase(owner, target, 250, %s)\n{\n}\n'%SW)
copy('00953d60','DragonFireBlastBase','{U}'+EH,CB,'PShot Line1')
DL='CCREATUREACTION_DRAGONFIREBLASTBASE JACKDRAGON_HOVER_PASS27'+EH
put('00953780','DragonFireBlastLeft',DL,'@::@(CThingCreatureBase& owner, CThing& target)\n    : CCreatureAction_DragonFireBlastBase(owner, target)\n{\n}\n')
clone('00953d30','DragonFireBlastLeft',DL+' CCREATUREACTION_DRAGONFIREBLASTBASE_CONSTRUCTORS')
put('009717a0','DuckAndCover','','@::@(CThingCreatureBase& owner, const C3DVector& pos)\n    : CCombatActionBase(owner, 150, %s)\n    , FacingDirection(pos)\n{\n}\n'%SW)
copy('00971870','DuckAndCover','',CB,'FacingDirection')
put('00977100','JackScream','JACK_STAGE3_ACTIONS_PASS26','@::@(CThingCreatureBase& owner)\n    : CCombatActionBase(owner, 250, %s)\n'%SW+ANIM%'SCREAM_INTO')
copy('009775f0','JackScream','JACK_STAGE3_ACTIONS_PASS26',CB,'PModeCountedPointer')
put('0097c920','ScorpionPrepareTailPlunge','{U}','@::@(CThingCreatureBase& owner, CThingCreatureBase& target)\n    : CCombatActionBase(owner, target, 250, %s)\n'%SW+ANIM%'RISE_PREPARE')
copy('0097cab0','ScorpionPrepareTailPlunge','{U}',CB,'TargetPos')
open(A+'e_rows.txt','w').write('\n'.join(rows)+'\n'); print(len(rows),'rows')
# CCreatureAction_PerformExpression (70 slots): switches and headers of the landed 00846BC0 (FrameUpdate of the same class)
def pe(a,leaf,body,sw=()):
    t=show(SRC[a]).split('\n'); hd=[x for x in t[:next(i for i,x in enumerate(t) if not x.startswith('//'))] if not x.startswith('// Leaf:')]
    if leaf: hd.insert(1,'// Leaf: '+leaf)
    hd.append('// Class %s: the shared headers in place of the local copies; the class table has retail\'s 70 slots.'%D)
    pp=[x for x in show(SRC['00846bc0']).split('\n') if x.startswith('#')]; pp=[x for x in pp if x.startswith('#define FABLE_RETAIL') or x.startswith('#include')]
    d=[x for x in pp if x[1]=='d']+['#define %s%s'%(R,x) for x in sw]; i=[x for x in pp if x[1]=='i']
    d=[x for x in d if not re.search('CTCINVENTORY|SOUNDPLAYER|_PLAYER$|DISKFILE|CWORLD|NCREATUREMODE|_CTCBASE$|STATTYPEFLAGS',x)]; i=['#include "engine/%s.h"'%x for x in ('CThingCreatureBase','CExpressionDef','CCreatureAction_PerformExpression')]
    open(A+'e/%s.cpp'%a,'w').write('\n'.join(hd+list(dict.fromkeys(d))+list(dict.fromkeys(i)))+'\n'+body); rows.append(a)
PE='CCreatureAction_PerformExpression'
pe('0084bd40','??0%s@@QAE@ABV0@@Z'%PE,PE+'::'+PE+'(const '+PE+'& other)\n    : CCreatureActionBase(other)\n'+''.join('    , %s(other.%s)\n'%(m,m) for m in 'PExpressionDef PPerformToThing ExpressionItemDefIndex EmoteIconAdded ReplacedAction Extended ButtonHeld SoundEffectID ExtraData1 ExtraData2'.split())+'{\n}\n',['CCREATUREACTIONBASE_COPYCTOR','CINTELLIGENTPOINTER_COPY'])
G='GetRandomAnimFromName(*PCreature, PExpressionDef->%s)'
def sa(m,ind): return ind+'SetAnimation(%s, -1.0f, 0.0f);\n'%(G%m)
pe('008430b0',None,PE+'::'+PE+'''(CThingCreatureBase& owner, CThing* performTo, const CDefPointer<const CExpressionDef>& def, long itemDefIndex, long duration, long extraData1, long extraData2)
    : CCreatureActionBase(owner, (float)duration, 0.0f, GetRandomAnimFromName(owner, def->Animation), CSoundPair(), 0, 0)
    , PExpressionDef(def)
    , PPerformToThing(performTo)
    , ExpressionItemDefIndex(itemDefIndex)
    , EmoteIconAdded(false)
    , ReplacedAction(false)
    , Extended(false)
    , ButtonHeld(false)
    , SoundEffectID(0)
    , ExtraData1(extraData1)
    , ExtraData2(extraData2)
{
    if (duration == 0.0f) {
        TotalTime = 0;
        return;
    }
    if (PExpressionDef->Extendable) {
        if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOtherInto != "") {
'''+sa('AnimationToOtherInto',' '*12)+'''            Extended = true;
        } else if (PExpressionDef->AnimationInto != "") {
'''+sa('AnimationInto',' '*12)+'''            Extended = true;
        } else {
'''+sa('Animation',' '*12)+'''        }
    } else if (PPerformToThing.GetPItem() && PExpressionDef->AnimationToOther != "") {
'''+sa('AnimationToOther',' '*8)+'''    }
}
''',['CCREATUREACTIONBASE_ANIMCTOR','CCREATUREACTIONBASE_SETANIMATION'])
open(A+'e_rows.txt','w').write('\n'.join(rows)+'\n'); print(len(rows),'rows')
import subprocess; subprocess.check_call(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/hdfix.py','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_4'])
