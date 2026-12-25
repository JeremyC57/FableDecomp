# hdr_fn2.py: the two header opt-ins of C_TABFN_2 (into in/C_TABFN_2/hdr)
import os
W=os.environ['W']; O=os.environ['L']+'/in/C_TABFN_2/hdr/'
rd=lambda h:open(f'{W}/rebuild/include/engine/{h}',newline='').read().replace('\r\n','\n')
t=rd('CTCPhysicsNavigator.h')
a='''class CTCPhysicsNavigator : public CTCPhysicsStandard {
public:
'''; i=t.index(a)+len(a); b='''#endif
protected:
#pragma pack(push, 1)
'''; j=t.index(b,i)+len('#endif\n'); old=t[i:j]
assert old.count('virtual')==4 and old.count('#ifdef')==1
new='''#ifdef FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE
    // Opt-in (row 0x00726700 ResetPosition): every virtual function that the class overrides, in the order of its class table 0x01266314, with the
    // access of Ego_r.pdb and FableWin.pdb (all public). Declarations only, no layout change.
    virtual void OnCreate();                                        // slot 4, 0x007268D0
    virtual CCharString GetClassTypeName() const;                   // slot 22, 0x007270E0
    virtual void SetPosition(const C3DVector&);                     // slot 30, 0x00726750
    virtual void ResetPosition(const C3DVector&);                   // slot 31, 0x00726700
    virtual void SetPositionToNavigateTo(const C3DVector&);         // slot 33, 0x00726920
    virtual void SetForcedToMovePos(const C3DVector&, bool);        // slot 34, 0x00727120
    virtual void EnableNavigator(bool);                             // slot 40, 0x00727110
    virtual bool IsNavigationEnabled() const;                       // slot 41, 0x00727100
    virtual void ApplyControlledImpulse(const C3DVector&);          // slot 81, 0x00726780
    virtual void Move();                                            // slot 87, 0x00726CE0
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo&) const;   // slot 89, 0x00726960
#else
'''
e=old.index('#ifdef FABLE_RETAIL_CTCPHYSICSNAVIGATOR_MOVE_PASS27'); m='    virtual void Move();\n'; assert old.count(m)==1
rest=old[e:].replace(m,'#ifndef FABLE_RETAIL_CTCPHYSICSNAVIGATOR_VTABLE\n'+m+'#endif\n')
t=t[:i]+new+old[:e]+'#endif\n'+rest+t[j:]
open(O+'CTCPhysicsNavigator.h','w',newline='').write(t)
t=rd('CTCUserActionPointBase.h')
i=t.index('class CTCSingleUserActionPoints : public CTCUserActionPointBase {\npublic:\n'); k='class CTCSingleUserActionPoints : public CTCUserActionPointBase {\npublic:\n'; i+=len(k)
old='''#ifdef FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
    virtual void OnCreate();
#endif
'''; assert t[i:].startswith(old)
t=t[:i]+'''#ifdef FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_VTABLE
    // Opt-in (row 0x007FEAF0 IsActionPointIndexBlocked): every virtual function that the class overrides, in the order of its class table
    // 0x01241EAC, with the access of Ego_r.pdb and FableWin.pdb (all public). Declarations only. Needs
    // FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32: the base introduces slot 28.
    virtual void OnCreate();                                             // slot 4, 0x007FE990
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x004E0368
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x004E036C
    virtual bool IsActionPointIndexBlocked(CThing&, C3DVector&, CRightHandedSet&, long) const;   // slot 28, 0x007FEAF0
#elif defined(FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE)
    virtual void OnCreate();
#endif
'''+t[i+len(old):]
open(O+'CTCUserActionPointBase.h','w',newline='').write(t)
