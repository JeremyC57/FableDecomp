# controls: errors in the row text and, for the shared classes, in the headers (a copy of the header is changed)
import os
R=os.environ['L']+'/r/C_PREDICATE_1/'; o=[]
A={3:'00ef6f40',4:'00ef6fe0',5:'00ef7060'}
for n,a in A.items():
    P='    P1 Predicate1;                                                       // +0x04\\n    P2 Predicate2;\\n'
    H=[('    virtual ~CPredicate_And() { }                                        // slot 2','    virtual ~CPredicate_And() { ::operator delete(this); }'),
       (P,'    P2 Predicate2;\\n    P1 Predicate1;\\n'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate1) { }\\n    virtual ~CPredicate_And() { }') if 0 else
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { *(void**)this = *(void**)&o; }\\n    virtual ~CPredicate_And() { }'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { P2 again(o.Predicate2); }\\n    virtual ~CPredicate_And() { }'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { ((long*)this)[sizeof(CPredicate_And) / 4] = 0; }\\n    virtual ~CPredicate_And() { }'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { ((long*)this)[-1] = 0; }\\n    virtual ~CPredicate_And() { }'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { ((long*)&o)[1] = 0; }\\n    virtual ~CPredicate_And() { }'),
       ('    virtual ~CPredicate_And() { }                                        // slot 2','    CPredicate_And(const CPredicate_And& o) : Predicate1(o.Predicate1), Predicate2(o.Predicate2) { ((long*)&Predicate2)[2] = 0; }\\n    virtual ~CPredicate_And() { }')]
    o+=['%s @CPredicate_And.h | %s | %s'%(a,x,y) for x,y in H]
    o+=['%s @CPredicateBase.h | %s | %s'%(a,x,y) for x,y in [
       ('    virtual bool operator()() const = 0;                                 // slot 0\\n    virtual CPredicateBase* Clone() const = 0;                           // slot 1','    virtual CPredicateBase* Clone() const = 0;\\n    virtual bool operator()() const = 0;'),
       ('    virtual ~CPredicateBase() { }','    ~CPredicateBase() { }')]]
TC='inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }'
for n,a in A.items():
    o+=['%s @CScriptThing.h | %s | %s'%(a,TC,y) for y in [
        'inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other) { PImp.Data = other.PImp.Data; PImp.Info = other.PImp.Info; }',
        'inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { if (PImp.Info) ++PImp.Info->RefCount; }',
        'inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other) { }']]
    o+=['%s @CScriptThing.h | %s | %s'%(a,'inline CScriptThing::~CScriptThing()\\n{\\n}\\n#endif\\n// Per-TU opt-ins (off by default), one switch per member',y+'\\n#endif\\n// Per-TU opt-ins (off by default), one switch per member') for y in [
        'inline CScriptThing::~CScriptThing() { PImp.Info = 0; }','inline CScriptThing::~CScriptThing() { if (PImp.Info && PImp.Info->RefCount == 1) PImp.Info->DeleteFunc(PImp.Info->Data); }']]
    o+=['%s @CIsThingAlive.h | %s | %s'%(a,'#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30\\n// Both script TUs expand the predicate cleanup at registration-generated Main.\\ninline NScript::CIsThingAlive::~CIsThingAlive() {}','#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30\\n'+y) for y in [
        'inline NScript::CIsThingAlive::~CIsThingAlive() { Thing.CScriptThing::~CScriptThing(); }']]
open(R+'ctl.txt','w').write('\n'.join(o)+'\n')
