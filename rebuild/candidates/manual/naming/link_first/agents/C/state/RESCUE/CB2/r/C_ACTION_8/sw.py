from virt import virt
def vl(c,skip=()): return ''.join('    virtual %s;%s\n'%(v[1],'' if v[3]!='F' else '   // FableWin.pdb only') for v in sorted(virt(c),key=lambda v:v[1]) if not any(' %s('%s in ' '+v[1] for s in skip))
BR={}; INCL={}
def vt(n,decl=None):
    c=X+n; decl=decl or vl(c); h=K.have(c); m=re.search(r'^class %s ?: ?public \w+ ?\{.*\n(public:\n)?'%c,h,re.M); U=c.upper()
    K.write(c,h[:m.end()]+'#ifdef %sVT_%s\n    // Opt-in %s, off by default: the virtual functions of the PDB class records; the class table then has retail\'s whole list. Declarations only.\npublic:\n%s#endif\n'%(R,U,D,decl)+h[m.end():]); K.done[c]=1
def u(n,s): return ' '.join(x.replace('~',(X+n).upper()) for x in s.split())
for n,s in (('CastAssassinRush','~ ~_TARGETCTOR ~_UNTARGETEDCTOR VT_~'),('CastBattleCharge','~_PROTOTYPE ~_CTOR VT_~'),('CastWillForceSpell','~_CLASS VT_~'),('DragonRearUpFull','~ VT_~'),('DragonRoar','VT_~')): vt(n); SW[X+n]=u(n,s)
SW[X+'MidAttackSide']=u('MidAttackSide','~_PROTOTYPE ~_OVERRIDES'); SW[X+'PlayCombatAnimation']=u('PlayCombatAnimation','~')+' PLAY_COMBAT_ANIMATION_ENTRY'; SW[X+'TeleportOut']='CCREATUREACTION_TELEPORT'
NOED={X+n for n in 'CastAssassinRush DragonRearUpFull DragonRoar MidAttackSide PlayCombatAnimation TeleportOut'.split()}
HAS=set('008ce3c0 008ce290 008bb200'.split())     # constructors the header declares already
SUB={'008b7f80':(('m_flag(flag)','FaceTarget(flag)'),('m_firstFrame','UsePhysics'),('m_started','AlwaysUseMovementInAnim')),'008b7ff0':(('m_looping(0)','FaceTarget(false)'),('m_flag(flag)','UsePhysics(flag)'),('m_started(0)','AlwaysUseMovementInAnim(false)')),
'008bcea0':(('TargetPos','TeleportPos'),),'008bcf20':(('TargetPos','TeleportPos'),('Instant(','CreateEffects(')),'008bcfb0':(('TargetPos','TeleportPos'),('Instant(','CreateEffects(')),
'008ce290':(('Override(0)','Override(false)'),),'008ce2f0':(('Override(0)','Override(false)'),('IsZTargetting(0)','IsZTargetting(false)')),'008ce3c0':(('Override(0)','Override(false)'),('IsZTargetting(0)','IsZTargetting(false)'))}
for n,t in (('ChargeStrike','0127B06C'),('ScorpionTailPlunge','01286494')):
    c=X+n; ds=[]
    K.new(c,B,B,'public:\n%s'+vl(c),'0x114',t,'81','No member of its own.'); SW[c]=''; NEWH.append(c)
