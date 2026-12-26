# C_SIG_4: rows of the four CCombatAction classes on the shared headers (whole class tables), headers' new switches. Base texts from HEAD.
import re,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_g/'; A=S+'lanes/CB2/r/C_SIG_4/'; I='rebuild/include/engine/'; F='FABLE_RETAIL_'
def show(p): return subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout.decode('latin-1').replace('\r\n','\n')
def src(a): return show(glob.glob(W+'rebuild/src/compiled/00/%s/*_%s.cpp'%(a[2:4],a))[0][len(W):])
def sub(t,o,n): assert t.count(o)==1,(t.count(o),o); return t.replace(o,n)
def hput(c,t): open(A+'inc/engine/%s.h'%c,'w',encoding='latin-1').write(t)
D='(account C, 2026-12-26), off by default'
# headers
c='CCombatAction_KickThingOnGround'; U=F+c.upper(); t=show(I+c+'.h')
i=t.index('    virtual void PerformAction();',t.index('_VIRTUAL_MODEL'))
t=t[:i]+'#ifdef %s_COPY_CTOR\n    // Opt-in %s: the copy constructor (Ego_r.pdb, FableWin.pdb), out of line in Fable.exe. Declaration only.\n    %s(const %s& other);   // 0x00880120\n#endif\n'%(U,D,c,c)+t[i:]
m=re.search(r'(    float         MoveToPos_X;.*?\n)(    float         MaxRunningSpeed;)',t,re.S)
t=t[:m.start()]+'#ifdef %s_VECTOR_MEMBERS\n    C3DVector     MoveToPos;                                 // +0x114, opt-in %s: the members in their own type (Ego_r.pdb)\n    C3DVector     Movement;                                  // +0x120\n#else\n'%(U,D)+m[1]+'#endif\n'+t[m.start(2):]
m=re.search(r'(FABLE_STATIC_ASSERT_AT\(\d+, offsetof\(%s, MoveToPos_X\).*?Movement_Z\) == 0x128\);\n)'%c,t,re.S); t=t.replace(m[1],'#ifndef %s_VECTOR_MEMBERS\n%s#endif\n'%(U,m[1]),1)
t=sub(t,'#include "engine/CCombatActionBase.h"\n','#include "engine/CCombatActionBase.h"\n#ifdef %s_VECTOR_MEMBERS\n#include "engine/C3DVector.h"\n#endif\n'%U); hput(c,t)
c='CCombatAction_StabThing'; U=F+c.upper(); t=show(I+c+'.h'); i=t.index('    virtual void PerformAction();')
hput(c,t[:i]+'#ifdef %s_COPY_CTOR\n    // Opt-in %s: the copy constructor (Ego_r.pdb, FableWin.pdb), out of line in Fable.exe. Declaration only.\n    %s(const %s& other);   // 0x008801C0\n#endif\n'%(U,D,c,c)+t[i:])
c='CCombatAction_GenericResponseToDrain'; U=F+c.upper(); t=show(I+c+'.h')
t=sub(t,'    virtual CCreatureActionBase* Clone() const;\n','''    virtual CCreatureActionBase* Clone() const;
#ifdef %sVT_%s
    // Opt-in %s: with these two and FABLE_RETAIL_KRAKEN_ROAR the class table 0x0125B024 has Fable.exe's 81 slots. Declarations only (FableWin.pdb).
    virtual void Initialise();                                            // slot 12 0x008676A0
#ifndef %s_RTTI_DECLS
    virtual bool IsAbleToBeAttacked() const;                              // slot 47 0x0066A6D0
#endif
#endif
'''%(F,c.upper(),D,U)); hput(c,t)
c='CCombatAction_FallStunned'; hput(c,'''#ifndef FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
#define FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CCombatActionBase.h"
class CCharString;
// Class table 0x012880E4 in Fable.exe (81 slots): the own functions carry their slot below, the others are those of CCombatActionBase.
// Virtual functions and constructor as in Ego_r.pdb and FableWin.pdb. No member of its own (Ego_r.pdb: the class has the size of its base).
class CCombatAction_FallStunned : public CCombatActionBase {
public:
    CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* other, const CCharString& animationName);   // 0x008EDA90
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008EDC10
    virtual void Initialise();                    // slot 12 0x008ED950
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_FallStunned) == 0x114);
#endif // FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
''')
# rows
PRE='CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR VT_CCOMBATACTIONBASE'.split()
def row(a,c,sw,inc,body,slots,fix=()):
    t=src(a); h=re.match(r'(//.*\n)+',t)[0]
    for o,n in fix: h=sub(h,o,n)
    h=re.sub(r'\n// Class \(account.*','',h)
    h+='// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail\'s %d slots.\n'%slots
    open(A+'e/%s.cpp'%a,'w',encoding='latin-1').write(h+''.join('#define %s%s\n'%(F,x) for x in PRE+sw)+''.join('#include "%s"\n'%x for x in ['fable_string.h','stlport/fable_containers.h','engine/CThingCreatureBase.h']+inc+['engine/CCreatureActionBase.h','engine/CCombatActionBase.h','engine/%s.h'%c])+body)
c='CCombatAction_GenericResponseToDrain'
row('0066a690',c,['VT_'+c.upper()],[],'''%s::%s(CThingCreatureBase& owner, CThing& thing)
    : CCombatActionBase(owner, thing, 250, CSoundPair())
{
}
'''%(c,c),81)
row('0066a880',c,['VT_'+c.upper()],[],'''CCreatureActionBase* %s::Clone() const
{
    return new %s(*this);
}
'''%(c,c),81)
c='CCombatAction_KickThingOnGround'; U=c.upper()
row('0087fd20',c,['CTCBASE','CTCPHYSICSBASE','CTCPHYSICSBASE_LASTPOSITION','CTHING_ORIGINAL_VTABLE',U+'_VIRTUAL_MODEL',U+'_CTOR',U+'_VECTOR_MEMBERS'],['engine/CTCPhysicsBase.h'],'''%s::%s(CThingCreatureBase& creature, CThing& thing)
    : CCombatActionBase(creature, thing, 150, CSoundPair())
{
    Movement = (thing.GetPhysicsTC()->GetPosition() - thing.GetPhysicsTC()->GetLastPosition())
             + (creature.GetPhysicsTC()->GetPosition() - creature.GetPhysicsTC()->GetLastPosition());
    MaxRunningSpeed = creature.GetMaxRunningSpeed(creature.GetPhysicsTC()->GetFacingVector());
}
'''%(c,c),81)
row('00880120',c,[U+'_VIRTUAL_MODEL',U+'_COPY_CTOR',U+'_VECTOR_MEMBERS'],[],'''%s::%s(const %s& other)
    : CCombatActionBase(other)
    , MoveToPos(other.MoveToPos)
    , Movement(other.Movement)
    , MaxRunningSpeed(other.MaxRunningSpeed)
{
}
'''%(c,c,c),81)
c='CCombatAction_StabThing'; U=c.upper()
row('0087fdf0',c,[U+'_VIRTUAL_MODEL',U+'_CTOR','CCOMBATACTIONBASE_INITIALISE'],[],'''%s::%s(CThingCreatureBase& creature, CThing& thing)
    : CCombatActionBase(creature, thing, 150, CSoundPair())
{
    SetCombatAnimation("STRIKE_STEALTH_STAB_BODY");
}
'''%(c,c),83)
row('008801c0',c,[U+'_VIRTUAL_MODEL',U+'_COPY_CTOR'],[],'''%s::%s(const %s& other)
    : CCombatActionBase(other)
    , StabPos_X(other.StabPos_X)
    , StabPos_Y(other.StabPos_Y)
    , StabPos_Z(other.StabPos_Z)
{
}
'''%(c,c,c),83)
c='CCombatAction_FallStunned'
row('008eda90',c,['CCOMBATACTIONBASE_INITIALISE'],[],'''%s::%s(CThingCreatureBase& owner, CThingCreatureBase* other, const CCharString& animationName)
    : CCombatActionBase(owner, *(other ? other : &owner), 250, CSoundPair())
{
    if (animationName == "")
        SetCombatAnimation("RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN");
    else
        SetCombatAnimation(animationName);
}
'''%(c,c),81)
