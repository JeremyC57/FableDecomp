import os,glob
L=os.environ['L']; D=L+'/v12/sh/inc/engine/'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/include/engine/'
def ed(n,*r):
    t=open(H+n,encoding='latin-1',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for a,b in r: assert t.count(a)==1,(n,t.count(a),a[:80]); t=t.replace(a,b)
    open(D+n,'w',encoding='latin-1',newline='').write(t.replace('\n','\r\n') if crlf else t)
X='FABLE_RETAIL_SHOT_DEFINITION_CLASSES'
ed('NThingShot_CTCShotDefinitionBase.h',
('#include "engine/CTCBase.h"\n#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT\n',
'''#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
// Opt-in (kit C_SHOTTAB_1): the shot definitions as whole classes, with every virtual function of their class tables (44 slots), the constructors and the members.
// Order, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. The derived classes stand in the other NThingShot_CTCShotDefinition*.h.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#include "engine/CThing.h"   // the inline getters below cast to CThing
#endif
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
'''),
('#ifdef FABLE_RETAIL_SHOT_BASE_CTOR_PASS33\n','#if defined(FABLE_RETAIL_SHOT_BASE_CTOR_PASS33) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)\n'),
('#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS) && defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT)\n','#if (defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS) && defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT)) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)\n'),
('#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_UPDATE\n','#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_UPDATE) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)\n'),
(' void OnCollisionProper(bool& killed_me);\n',''' void OnCollisionProper(bool& killed_me);
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
 bool HasPassedTarget() const;   // 0x007BF3D0
#endif
'''),
('#ifdef FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26\n','#if defined(FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)\n'),
('#ifdef FABLE_RETAIL_SHOT_ONHIT_PASS29\n','''#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
    void SetMultiArrowShotType(bool multi_arrow) { MultiArrowShotType = multi_arrow; }   // both PDBs; expanded in 0x007BBC65
    bool IsToDie() const;                                               // 0x007BED10
    CThing* GetPBestCollisionThing() const { return PBestCollisionThing.Get(); }                        // both PDBs; expanded in 0x007BDAC7
    void SetBestCollisionType(ECollideType type) { BestCollisionType = type; }                          // both PDBs; expanded in 0x007BDAC7
#endif
#ifdef FABLE_RETAIL_SHOT_ONHIT_PASS29
'''),
('#ifdef FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23\n','#if defined(FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)\n'))
ed('NThingShot_CTCShotDefinitionThrowPredictive.h',)
p=D+'NThingShot_CTCShotDefinitionThrowPredictive.h'; t=open(p,encoding='latin-1',newline='').read(); a='#ifdef FABLE_RETAIL_THROW_CTOR_PASS33'; assert t.count(a)==2
open(p,'w',encoding='latin-1',newline='').write(t.replace(a,'#if defined(FABLE_RETAIL_THROW_CTOR_PASS33) || defined(%s)'%X))
p='NThingShot_CTCShotDefinitionSpreadShotProjectile.h'; ed(p); p=D+p; t=open(p,encoding='latin-1',newline='').read(); a='#ifdef FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33'; assert t.count(a)==2
open(p,'w',encoding='latin-1',newline='').write(t.replace(a,'#if defined(FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33) || defined(%s)'%X))
ed('NThingShot_CTCShotDefinitionDragonFireball.h',
('#ifdef FABLE_RETAIL_DRAGON_FIREBALL_MOVEMENT_PASS30\n','#if defined(FABLE_RETAIL_DRAGON_FIREBALL_MOVEMENT_PASS30) || defined(%s)\n'%X),
('class CTCShotDefinitionDragonFireball : public CTCShotDefinitionBase {\n','''class CTCShotDefinitionDragonFireball : public CTCShotDefinitionBase {
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:
    CTCShotDefinitionDragonFireball(CThing&);
    virtual CCharString GetClassTypeName() const;
#endif
'''))
ed('NThingShot_CTCShotDefinitionDrainLife.h',
('#ifdef FABLE_RETAIL_DRAIN_LIFE_CTOR_PASS33\n','#if defined(FABLE_RETAIL_DRAIN_LIFE_CTOR_PASS33) || defined(%s)\n'%X),
('#ifdef FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26\n','#if defined(FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26) || defined(%s)\n'%X))
ed('NThingShot_CTCShotDefinitionMultiArrow.h',
('#ifdef FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23\n','''#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:   // both PDBs mark the destructor as made by the compiler, so none is declared
    CTCShotDefinitionMultiArrow(CThing&);
    virtual CCharString GetClassTypeName() const;
    virtual float GetShotDamage() const;
#endif
#ifdef FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
'''),
('#ifdef FABLE_RETAIL_MULTIARROW_GRAPHICS\n','#if defined(FABLE_RETAIL_MULTIARROW_GRAPHICS) || defined(%s)\n'%X),
('#ifdef FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26\n','#if defined(FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26) || defined(%s)\n'%X))
ed('NThingShot_CTCShotDefinitionNymphFun.h',
('    virtual void InitMovement();                                        // 0x007BC004 (slot 33)\n','''    virtual void InitMovement();                                        // 0x007BC004 (slot 33)
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
    CTCShotDefinitionNymphFun(CThing&);
    virtual CCharString GetClassTypeName() const;
    virtual void UpdateMovement();
    virtual void OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*);
#endif
'''))
t=open(H+'NThingShot_CTCShotDefinitionProjectilePredictive.h',encoding='latin-1').read(); a='#ifdef FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33'; print(t.count(a))
ed('NThingShot_CTCShotDefinitionProjectilePredictive.h',
('#include "engine/NThingShot_CTCShotDefinitionBase.h"\n','#ifdef '+X+'\n// The primitive handle at +0x9C, read before the base class: its destructor is expanded in the compiler-made ~CTCShotDefinitionProjectile (0x004DC9D2).\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30\n#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30\n#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE\n#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30\n#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE\n#include "engine/CEnginePrimitiveHandle.h"\n#endif\n#include "engine/NThingShot_CTCShotDefinitionBase.h"\n'),
(a+'\n#include',('#if defined(FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33) || defined(%s)'%X)+'\n#include'),
(a+'\npublic:',('#if defined(FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33) || defined(%s)'%X)+'\npublic:'),
('#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONPROJECTILE_INITMOVEMENT\n','#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONPROJECTILE_INITMOVEMENT) || defined(%s)\n'%X),
('class CTCShotDefinitionProjectilePredictive : public CTCShotDefinitionProjectile {\n','''class CTCShotDefinitionProjectilePredictive : public CTCShotDefinitionProjectile {
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:
    CTCShotDefinitionProjectilePredictive(CThing&);
    virtual CCharString GetClassTypeName() const;
#endif
'''),
('#ifdef FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26\n','#if defined(FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26) || defined(%s)\n'%X))
def new(c,base,hdr,notes,body,size):
    g='FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITION%s_H'%c.upper()
    open(D+'NThingShot_CTCShotDefinition%s.h'%c,'w').write('''#ifndef %s
#define %s
%s
// Virtual functions, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. Needs FABLE_RETAIL_SHOT_DEFINITION_CLASSES (kit C_SHOTTAB_1).
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/%s"
namespace NThingShot {
class CTCShotDefinition%s : public CTCShotDefinition%s {
%s};
FABLE_STATIC_ASSERT(sizeof(CTCShotDefinition%s)==%s);
}
#endif
#endif
'''%(g,g,notes,hdr,c,base,body,c,size))
B='NThingShot_CTCShotDefinitionBase.h'; P='NThingShot_CTCShotDefinitionProjectilePredictive.h'
new('TearInGround','Base',B,'// NThingShot::CTCShotDefinitionTearInGround: class table 0x0123CF9C, base CTCShotDefinitionBase; no members of its own (Ego_r.pdb).','''public:
    CTCShotDefinitionTearInGround(CThing&);
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();                                         // slot 33, 0x007BC8FC
    virtual void UpdateMovement();                                       // slot 35, 0x007BBDCA
    virtual void OnPassingTarget();                                      // slot 41, 0x007BBE24
''','0x9c')
new('ForcePushBall','Projectile',P,'// NThingShot::CTCShotDefinitionForcePushBall: class table 0x01240FAC, base CTCShotDefinitionProjectile; one member of its own (Ego_r.pdb, four bytes lower in Fable.exe).','''public:
    CTCShotDefinitionForcePushBall(CThing&);
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitAttachedEffects();                                  // slot 34, 0x007BE3E0
    virtual void OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*);   // slot 28, 0x007BE0F9
    float DistanceToPush;                                                // +0xa4
''','0xa8')
new('FireballSpell','Projectile',P,'// NThingShot::CTCShotDefinitionFireballSpell: class table 0x01241064, base CTCShotDefinitionProjectile; no members of its own (Ego_r.pdb).','''public:
    CTCShotDefinitionFireballSpell(CThing&);
    virtual ~CTCShotDefinitionFireballSpell();                           // 0x007BD7CA
    virtual CCharString GetClassTypeName() const;
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory&);     // slot 30, 0x004DCB11
protected:
    virtual void OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*);   // slot 28, 0x007BDE31
''','0xa4')

import re
for f in glob.glob(D+'*.h'):
    t=open(f,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    def f2(m): return m[0]+(nl+'#ifdef '+X+nl if 'Throw' in f or 'Spread' in f or 'DrainLife' in f or 'ProjectilePred' in f else nl)+'    static CTCBase* FABLE_FASTCALL Alloc(CThing&);'+(nl+'#endif' if 'Throw' in f or 'Spread' in f or 'DrainLife' in f or 'ProjectilePred' in f else '')
    if f.endswith('DefinitionBase.h'): continue
    u=re.sub(r'^ *(?:public: *)?CTCShotDefinition\w+\(CThing& ?\w*\);[^\r\n]*',f2,t,flags=re.M); print(os.path.basename(f),u.count(' Alloc(CThing&)'))
    open(f,'w',encoding='latin-1',newline='').write(u)
f=D+'NThingShot_CTCShotDefinitionProjectilePredictive.h'; t=open(f,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
a='    CTCShotDefinitionProjectilePredictive(CThing&);'+nl+'#ifdef '+X+nl+'    static CTCBase* FABLE_FASTCALL Alloc(CThing&);'+nl+'#endif'+nl; assert t.count(a)==1
open(f,'w',encoding='latin-1',newline='').write(t.replace(a,'    CTCShotDefinitionProjectilePredictive(CThing&);'+nl+'    static CTCBase* FABLE_FASTCALL Alloc(CThing&);'+nl))
os.makedirs(D+'../stlport',exist_ok=True); n='stlport/fable_algorithm.h'; t=open(H+'../'+n,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
a='template <class _InputIter,class _OutputIter,class _Tp>'+nl+'inline _OutputIter remove_copy('; assert t.count(a)==1
i=t.index(a); j=t.index('template <class _ForwardIter,class _Tp>'+nl+'inline _ForwardIter remove(',i)
b='''#ifdef FABLE_RETAIL_STLP_REMOVE_COPY_OUTOFLINE
// Nested opt-in (row 0x007C21A0 CTCShotDefinitionBase::Update): remove_copy called out of line (0x00737AD0 for CIntelligentPointer<const CThing>). Declaration only.
template <class _InputIter,class _OutputIter,class _Tp>
_OutputIter FABLE_FASTCALL remove_copy(_InputIter __first,_InputIter __last,_OutputIter __result,const _Tp& __val);
#else
'''.replace('\n',nl)
open(D+'../'+n,'w',encoding='latin-1',newline='').write(t[:i]+b+t[i:j]+'#endif'+nl+t[j:])
ed('CThingObject.h',('#ifdef FABLE_RETAIL_CTHINGOBJECT_OVERRIDES\n','''#ifdef FABLE_RETAIL_CTHINGOBJECT_WORLDUPDATE
    // Opt-in (row 0x00704150): the world update and what it calls. Spelling and access: Ego_r.pdb + FableWin.pdb. Declarations only.
protected:
    void WorldUpdateWeaponTrails();                                      // 0x007034D0
#ifndef FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
public:
    virtual bool WorldUpdate();                                          // slot 19, 0x00704150
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
'''))
# the static class names, defined in the class (retail expands them in CTCBase::RegisterTCs 0x004EE23F and keeps one copy each)
D=L+'/v12/sh/inc/engine/'; tot=0
for f in glob.glob(D+'NThingShot_*.h'):
    if f.endswith('DefinitionBase.h'): continue
    t=open(f,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; o=[]; c=None
    for l in t.split(nl):
        m=re.match(r'\s*class (CTCShotDefinition\w+)\b[^;]*$',l); c=m[1] if m else c; o.append(l)
        if ' Alloc(CThing&);' in l: tot+=1; o.append('    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("%s", -1); }'%c)
    open(f,'w',encoding='latin-1',newline='').write(nl.join(o))
print('names',tot)
f=D+'NThingShot_CTCShotDefinitionBase.h'; t=open(f,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
for a,b in (('#include "engine/CThing.h"   // the inline getters below cast to CThing'+nl,'#define FABLE_RETAIL_CCHARSTRING'+nl+'#include "fable_string.h"'+nl+'#include "engine/CThing.h"   // the inline getters below cast to CThing'+nl),
            (' bool HasPassedTarget() const;   // 0x007BF3D0'+nl,' bool HasPassedTarget() const;   // 0x007BF3D0'+nl+' float GetInitialVelocity() const;   // 0x007BEFB0'+nl),
            ('#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_GETINITIALVELOCITY','#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_GETINITIALVELOCITY) && !defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)')):
    assert t.count(a)==1,a; t=t.replace(a,b)
open(f,'w',encoding='latin-1',newline='').write(t)
D=L+'/v12/sh/inc/engine/'
def ed2(n,*r):
    t=open(D+n,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    for a,b in r: a=a.replace('\n',nl); b=b.replace('\n',nl); assert t.count(a)==1,(n,t.count(a),a); t=t.replace(a,b)
    open(D+n,'w',encoding='latin-1',newline='').write(t)
ed2('NThingShot_CTCShotDefinitionBase.h',('#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SELFROWS_P3_A1_1\n    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).\n    // row 0x007BED90',
 '#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SELFROWS_P3_A1_1) || defined('+X+')\n    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).\n    // row 0x007BED90'))
ed2('NThingShot_CTCShotDefinitionDrainLife.h',('#ifdef FABLE_RETAIL_DRAIN_PULSE_PASS29\npublic:','#if defined(FABLE_RETAIL_DRAIN_PULSE_PASS29) || defined('+X+')\npublic:'))
ed2('NThingShot_CTCShotDefinitionBase.h',('#ifdef FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26\n','#if defined(FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26) || defined('+X+')\n'))
import re
_t=open(H+'CTCNymph.h',encoding='latin-1',newline='').read().replace('\r\n','\n'); _l=[x for x in _t.split('\n') if 'StatGetInterfaceType()' in x]; assert len(_l)==1
ed('CTCNymph.h',(_l[0]+'\n',_l[0]+'''
#ifdef FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
    // Opt-in (kit C_SHOTTAB_1): public static, __fastcall, in Ego_r.pdb and FableWin.pdb.
    static void FABLE_FASTCALL MakeSummonedCreaturesImmuneToTrap(CTCTrapBase* trap);   // 0x0080F240
#endif
'''),('class CThingCreatureBase;\n','''class CThingCreatureBase;
#ifdef FABLE_RETAIL_CTCNYMPH_SUMMONED_IMMUNE_TO_TRAP
class CTCTrapBase;
#endif
'''))
# the assertions keep the numbers of the landed lines, and the block of FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23 its landed text: rows outside the kit see no change
def post(n,*r):
    t=open(D+n,encoding='latin-1',newline='').read(); e='\r\n' if '\r\n' in t else '\n'
    for a,b in r: a=a.replace('\n',e); b=b.replace('\n',e); assert t.count(a)==1,(n,t.count(a),a[:70]); t=t.replace(a,b)
    open(D+n,'w',encoding='latin-1',newline='').write(t)
post('NThingShot_CTCShotDefinitionNymphFun.h',('FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionNymphFun)','FABLE_STATIC_ASSERT_AT(16, sizeof(CTCShotDefinitionNymphFun)'))
post('NThingShot_CTCShotDefinitionDragonFireball.h',('FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionDragonFireball)','FABLE_STATIC_ASSERT_AT(10, sizeof(CTCShotDefinitionDragonFireball)'))
post('NThingShot_CTCShotDefinitionSpreadShotProjectile.h',('FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionQueenHornetShot)','FABLE_STATIC_ASSERT_AT(24, sizeof(CTCShotDefinitionQueenHornetShot)'))
post('NThingShot_CTCShotDefinitionMultiArrow.h',('''virtual ~CTCShotDefinitionMultiArrow();
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionMultiArrow", -1); }
#endif
''','''virtual ~CTCShotDefinitionMultiArrow();
#endif
'''))
