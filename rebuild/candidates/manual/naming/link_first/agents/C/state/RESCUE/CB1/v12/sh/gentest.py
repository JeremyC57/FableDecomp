"""gentest.py: writes tests that compile and run the row's own code (test/ADDR_test.cpp). Landed file name of the row = its source's name in the head export."""
import glob,os
L=os.environ['L']; D=L+'/v12/sh/'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
def inc(a):
    f=glob.glob(H+a[:2]+'/'+a[2:4]+'/*_'+a+'.cpp'); assert len(f)==1; return f[0].split('rebuild/')[1]
def t(a,pre,body,ok=None,head='',end=True):
    ok=ok or a+'_TEST PASS'
    s='#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n#include <cmath>\n#include <new>\n'
    s+='#define private public     // the test sets the members the row reads\n#define protected public\n'+head+'#include "../%s"   // the row\'s own code\n#undef private\n#undef protected\n\n'%inc(a)
    s+=pre.strip('\n')+'\n\nstatic int g_fails = 0;\n#define CHECK(c) do { if (!(c)) { ++g_fails; std::printf("FAIL %d: %s\\n", __LINE__, #c); } } while (0)\n\nint main()\n{\n'+body.strip('\n')
    s+='\n    if (g_fails) { std::printf("%s\\n"); return 1; }\n    std::printf("%s\\n");\n    return 0;\n}\n'%(ok.replace('PASS','FAIL').replace('_OK','_FAIL'),ok)
    open(D+'test/'+a+'.cpp','w').write(s)
MK='''
template <class T> static T* Raw()   // storage of the class, all zero: no constructor runs
{
    void* block = std::malloc(sizeof(T)); std::memset(block, 0, sizeof(T)); return static_cast<T*>(block);
}
'''
VT='''
static void SetTable(void* object, void** table) { *static_cast<void***>(object) = table; }
'''
PTR='''
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }   // the test keeps the object itself in PData
static void Point(CBaseIntelligentPointer& pointer, const void* thing) { pointer.PData = reinterpret_cast<CBaseObjectPointer*>(const_cast<void*>(thing)); }
'''
S='NThingShot::CTCShotDefinition'
t('007bbb35',MK,'''
    // The function is empty: it returns and leaves the object as it is.
    '''+S+'''NymphFun* shot = Raw<'''+S+'''NymphFun>();
    std::memset(shot, 0x5A, sizeof(*shot));
    shot->'''+S+'''NymphFun::UpdateMovement();
    for (unsigned int i = 0; i < sizeof(*shot); ++i) CHECK(reinterpret_cast<unsigned char*>(shot)[i] == 0x5A);
''','PASS_007bbb35')
t('007bbc47',MK+VT+'''
static bool g_passed = true;
static int g_calls = 0, g_argument = -1;
static void* g_self = 0;
bool '''+S+'''Base::HasPassedTarget() const { return g_passed; }
static void __fastcall EnableGravity(void* self, void*, bool enable) { ++g_calls; g_self = self; g_argument = enable; }
''','''
    void* table[72] = { 0 }; table[38] = (void*)&EnableGravity;   // slot 38 of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics;
    '''+S+'''Projectile* shot = Raw<'''+S+'''Projectile>(); shot->ParentThing = thing;
    // the target is passed: the slot is called with true
    shot->'''+S+'''Projectile::UpdateMovement();
    CHECK(g_calls == 1 && g_argument == 1 && g_self == physics);
    // not passed: the slot is not called
    g_passed = false; g_argument = -1;
    shot->'''+S+'''Projectile::UpdateMovement();
    CHECK(g_calls == 1 && g_argument == -1);
''','BEHAVIOR_OK')
t('007bbdca',MK+VT+'''
static int g_gravity = -1, g_positions = 0;
static CWorldMap* g_map = 0;
CWorldMap& CTCBase::GetWorldMap() { return *g_map; }
float CWorldMap::GetGroundSizeZAt(const C3DVector& position) const { return position.X + position.Y; }
static void __fastcall EnableGravity(void*, void*, bool enable) { g_gravity = enable; }
static void __fastcall SetPosition(CTCPhysicsBase* self, void*, const C3DVector& position) { ++g_positions; const_cast<C3DVector&>(self->GetPosition()) = position; }
''','''
    void* table[72] = { 0 }; table[30] = (void*)&SetPosition; table[38] = (void*)&EnableGravity;   // slots of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; g_map = Raw<CWorldMap>();
    const_cast<C3DVector&>(physics->GetPosition()) = C3DVector(1.0f, 2.0f, 9.0f);
    '''+S+'''TearInGround* shot = Raw<'''+S+'''TearInGround>(); shot->ParentThing = thing;
    shot->'''+S+'''TearInGround::UpdateMovement();
    const C3DVector& position = physics->GetPosition();
    CHECK(g_positions == 1 && g_gravity == 0);
    CHECK(position.X == 1.0f && position.Y == 2.0f && position.Z == 3.0f);
''')
t('007bdac7',MK+VT+PTR+'''
static CThing* g_alive[4];
static bool Alive(const void* thing) { for (int i = 0; i < 4; ++i) if (thing && g_alive[i] == thing) return true; return false; }
static bool Alive(const CIntelligentPointer<CThing>& pointer) { return Alive(static_cast<const void*>(pointer.Get())); }
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing) { return Alive(thing); }
static int g_base = 0, g_healed = 0; static void* g_healedThing = 0; static float g_amount = 0; static bool g_show = false;
static int g_killed = 0; static CThing* g_killedThing = 0;
void '''+S+'''Base::UpdateCollision(bool& killed_me) { ++g_base; killed_me = false; }
void CThing::Kill(bool) { ++g_killed; g_killedThing = this; }
static void __fastcall ModifyHealth(void* self, void*, float amount, bool show) { ++g_healed; g_healedThing = self; g_amount = amount; g_show = show; }
''','''
    void* table[72] = { 0 }; table[59] = (void*)&ModifyHealth;   // slot 59 of CThingPhysical
    CThingPhysical* target = Raw<CThingPhysical>(); CThingPhysical* other = Raw<CThingPhysical>(); CThing* soul = Raw<CThing>();
    SetTable(target, table); SetTable(other, table);
    '''+S+'''DrainLife* shot = Raw<'''+S+'''DrainLife>();
    shot->AmountToHeal = 7.5f; Point(shot->PSoulEffect, soul); g_alive[2] = soul;
    bool finished = false;
#define UPDATE() shot->'''+S+'''DrainLife::UpdateCollision(finished)
    // dead target: kill the soul effect, finished
    Point(shot->PTargetThing, target); Point(shot->PBestCollisionThing, other);
    shot->BestCollisionType = (ECollideType)5;
    UPDATE();
    CHECK(finished && g_killed == 1 && g_killedThing == soul && shot->BestCollisionType == 5 && g_base == 1);
    // alive target, hit something else: keep going
    g_alive[0] = target; g_alive[1] = other;
    UPDATE();
    CHECK(!finished && shot->BestCollisionType == 0 && g_killed == 1 && g_healed == 0);
    // alive target hit, healable
    Point(shot->PBestCollisionThing, target); target->ThingTypeFlags = 2;
    UPDATE();
    CHECK(finished && g_healed == 1 && g_healedThing == target && g_amount == 7.5f && g_show && g_killed == 2);
    // not healable flag
    target->ThingTypeFlags = 0xfd;
    UPDATE();
    CHECK(finished && g_healed == 1 && g_killed == 3);
    // soul effect dead: no kill
    g_alive[2] = 0; target->ThingTypeFlags = 2;
    UPDATE();
    CHECK(finished && g_healed == 2 && g_killed == 3);
    // null target
    Point(shot->PTargetThing, 0); g_alive[2] = soul;
    UPDATE();
    CHECK(finished && g_killed == 4 && g_healed == 2);
''')
t('007bed10',MK+'''
static long g_frame = 0;
long __fastcall CWorld::GetFrame() { return g_frame; }
''','''
    '''+S+'''Base* shot = Raw<'''+S+'''Base>();
    shot->DieOnFrame = 0;  g_frame = 100; CHECK(!shot->IsToDie());   // no frame set: never
    shot->DieOnFrame = -5; g_frame = 100; CHECK(!shot->IsToDie());
    shot->DieOnFrame = 10; g_frame = 20;  CHECK(shot->IsToDie());    // the frame is past
    shot->DieOnFrame = 10; g_frame = 10;  CHECK(!shot->IsToDie());   // on the frame itself: not yet
    shot->DieOnFrame = 10; g_frame = 5;   CHECK(!shot->IsToDie());
''','BEHAVIOR_PASS')
STR='''
static const char*& Text(const CCharString& text) { return *reinterpret_cast<const char**>(const_cast<CCharString*>(&text)); }   // the test keeps the literal itself
CCharString::CCharString(const char* text, long) { Text(*this) = text; }
CCharString::~CCharString() { }
'''
TCS='''
typedef std::pair<ETCInterfaceType, CTCBase*> CEntry;
static void SetComponents(CThing* thing, CEntry* first, CEntry* last)   // sorted by type; the presence bits are set by Has()
{
    CEntry** list = reinterpret_cast<CEntry**>(&thing->Components); list[0] = first; list[1] = last; list[2] = last;
}
static void Has(CThing* thing, int type, bool on)
{
    unsigned long* bits = reinterpret_cast<unsigned long*>(&thing->UsingComponents);
    if (on) bits[type >> 5] |= 1UL << (type & 31); else bits[type >> 5] &= ~(1UL << (type & 31));
}
'''
t('007bf3d0',MK+TCS,'''
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); CThing* thing = Raw<CThing>();
    CEntry entries[1] = { CEntry(TCI_PHYSICS, physics) }; SetComponents(thing, entries, entries + 1); Has(thing, TCI_PHYSICS, true);
    '''+S+'''Base* shot = Raw<'''+S+'''Base>(); shot->ParentThing = thing;
    C3DVector target(2.0f, 0.0f, 0.0f); std::memcpy(shot->TargetPos, &target, sizeof(target));
    // moved from 0 to 1, the target at 2 is still ahead
    physics->OldPosition = C3DVector(0.0f, 0.0f, 0.0f); physics->Position = C3DVector(1.0f, 0.0f, 0.0f);
    CHECK(!shot->HasPassedTarget());
    // moved from 1 to 3: the target lies behind
    physics->OldPosition = C3DVector(1.0f, 0.0f, 0.0f); physics->Position = C3DVector(3.0f, 0.0f, 0.0f);
    CHECK(shot->HasPassedTarget());
''')
t('007bc8fc',MK+VT+PTR+STR+'''
static bool g_alive = true;
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing) { return thing != 0 && g_alive; }
long CMainGameComponent::ConstantFPS = 30;
static CWorldMap* g_map = 0; static C3DVector g_target(3.0f, 4.0f, 0.0f), g_velocity(0.0f, 0.0f, 0.0f);
static int g_components = 0, g_updates = 0, g_resets = 0, g_velocities = 0; static unsigned long g_flags = 0; static const char* g_component = "";
CWorldMap& CTCBase::GetWorldMap() { return *g_map; }
float CWorldMap::GetGroundSizeZAt(const C3DVector&) const { return 1.0f; }
C3DVector __fastcall NThingShot::GetCreatureFireAtPos(const CThing&) { return g_target; }
C3DVector& C3DVector::AccurateNormalise() { float length = (float)std::sqrt(X * X + Y * Y + Z * Z); X /= length; Y /= length; Z /= length; return *this; }
void CTCPhysicsBase::SetVelocity(const C3DVector& velocity) { ++g_velocities; g_velocity = velocity; }
CTCBase* CThing::AddTC(const CCharString& name, bool, const CTCParamsBase*) { ++g_components; g_component = Text(name); return 0; }
static void __fastcall ResetPosition(CTCPhysicsBase* self, void*, const C3DVector& position) { ++g_resets; const_cast<C3DVector&>(self->GetPosition()) = position; }
static void __fastcall SetInteractionFlags(void*, void*, unsigned long flags) { g_flags = flags; }
static void __fastcall UpdateMovement(void*, void*) { ++g_updates; }
static bool Near(float a, float b) { return std::fabs(a - b) < 1e-5f; }
''','''
    void* physicsTable[72] = { 0 }; physicsTable[31] = (void*)&ResetPosition; physicsTable[43] = (void*)&SetInteractionFlags;   // slots of CTCPhysicsBase
    void* shotTable[44] = { 0 }; shotTable[35] = (void*)&UpdateMovement;
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, physicsTable);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; g_map = Raw<CWorldMap>(); CThing* target = Raw<CThing>();
    CThingShotDef* def = Raw<CThingShotDef>(); def->Speed = 30.0f;
    '''+S+'''TearInGround* shot = Raw<'''+S+'''TearInGround>(); SetTable(shot, shotTable);
    shot->ParentThing = thing; Point(shot->PTargetThing, target); shot->PShotDef.Object = def;
    // target alive: starts two units ahead on the ground and flies along it, speed / frames per second
    physics->Position = C3DVector(0.0f, 0.0f, 5.0f);
    shot->'''+S+'''TearInGround::InitMovement();
    CHECK(Near(physics->Position.X, 1.2f) && Near(physics->Position.Y, 1.6f) && physics->Position.Z == 1.0f);
    CHECK(Near(g_velocity.X, 0.6f) && Near(g_velocity.Y, 0.8f) && g_velocity.Z == 0.0f);
    CHECK(g_resets == 1 && g_velocities == 1 && g_flags == 0x14 && g_updates == 1);
    CHECK(g_components == 1 && std::strcmp(g_component, "CTCHitOnCollision") == 0);
    // target dead: nothing happens
    g_alive = false; physics->Position = C3DVector(0.0f, 0.0f, 5.0f);
    shot->'''+S+'''TearInGround::InitMovement();
    CHECK(g_components == 1 && g_updates == 1 && physics->Position.Z == 5.0f);
''')
t('007c21a0',MK+VT+'''
// CIntelligentPointer over the thing itself: what the header leaves to other rows
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
typedef CIntelligentPointer<const CThing> CThingPointer;
static bool Same(const CBaseIntelligentPointer& a, const CBaseIntelligentPointer& b) { return a.GetPItem() == b.GetPItem(); }
namespace std {
template <class I, class T> I __fastcall __find(I first, I last, const T& value, const random_access_iterator_tag&) { while (first != last && !Same(*first, value)) ++first; return first; }
template <class I, class O, class T> O __fastcall remove_copy(I first, I last, O out, const T& value) { for (; first != last; ++first) if (!Same(*first, value)) { out->SetPItem(first->GetPItem()); ++out; } return out; }
template <class T, class A> typename vector<T, A>::iterator vector<T, A>::erase(iterator first, iterator last) { this->_M_finish = first + (this->_M_finish - last); return first; }
}
static char g_log[256];
static void Log(const char* text) { std::strcat(g_log, text); std::strcat(g_log, ","); }
static bool g_passed = true, g_collides = true, g_moving = false, g_killed = false; static long g_frame = 0; static CWorld* g_world = 0;
long CMainGameComponent::ConstantFPS = 30;
long __fastcall CWorld::GetFrame() { return g_frame; }
CWorld& CTCBase::GetWorld() const { return *g_world; }
bool '''+S+'''Base::HasPassedTarget() const { return g_passed; }
void '''+S+'''Base::OnCollisionProper(bool& killed_me) { Log(killed_me ? "proper1" : "proper0"); }
void CThing::Kill(bool now) { g_killed = now; Log("kill"); }
void CTCPhysicsBase::SetAsMoving(bool moving) { g_moving = moving; Log("moving"); }
static void __fastcall UpdateMovement(void*, void*) { Log("move"); }
static void __fastcall UpdateFacingDirection(void*, void*) { Log("orient"); }
static void __fastcall UpdateCollision(void*, void*, bool& killed_me) { killed_me = g_collides; Log("check"); }
static void __fastcall UpdateEffects(void*, void*) { Log("post"); }
static void __fastcall UpdateCreatureAwarenessOfMe(void*, void*) { Log("aware"); }
static void __fastcall OnSubShotTrigger(void*, void*) { Log("sub"); }
static void __fastcall OnPassingTarget(void*, void*) { Log("passed"); }
''','''
    void* table[44] = { 0 };
    table[35] = (void*)&UpdateMovement; table[36] = (void*)&UpdateFacingDirection; table[37] = (void*)&UpdateCollision; table[38] = (void*)&UpdateEffects;
    table[39] = (void*)&UpdateCreatureAwarenessOfMe; table[40] = (void*)&OnSubShotTrigger; table[41] = (void*)&OnPassingTarget;
    CThing* owner = Raw<CThing>(); owner->PhysicsTC = Raw<CTCPhysicsBase>(); g_world = Raw<CWorld>();
    CBaseObject* a = reinterpret_cast<CBaseObject*>(Raw<CThing>()); CBaseObject* b = reinterpret_cast<CBaseObject*>(Raw<CThing>());
    CThingPointer* items = static_cast<CThingPointer*>(std::malloc(4 * sizeof(CThingPointer)));
    for (int i = 0; i < 4; ++i) new (static_cast<void*>(items + i)) CThingPointer;
    items[0].SetPItem(a); items[2].SetPItem(b);
    CThingShotDef* def = Raw<CThingShotDef>(); def->NumSubShots = 2; def->SubShotCreationTime = 1.0f; def->RemoveMainShotOnSubShotCreation = true;
    '''+S+'''Base* shot = Raw<'''+S+'''Base>(); SetTable(shot, table);
    shot->ParentThing = owner; shot->HitThingsList._M_start = items; shot->HitThingsList._M_finish = items + 4; shot->PShotDef.Object = def; shot->StartFrame = 100;
    // collision: early return after the empty pointers are taken out, no later steps
    shot->Update();
    CHECK(std::strcmp(g_log, "passed,move,orient,check,proper1,") == 0);
    CHECK(shot->PassedTarget && shot->HitThingsList.end() - shot->HitThingsList.begin() == 2);
    CHECK(items[0].GetPItem() == a && items[1].GetPItem() == b);
    // no collision, creation time not reached (frame 115 => 0.5 s < 1 s)
    g_collides = false; g_frame = 115; g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,post,aware,moving,") == 0);
    CHECK(!shot->SubShotsTriggered && g_moving);
    // creation time reached: the sub-shots fire once and the shot is killed
    g_frame = 130; g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,sub,kill,post,aware,moving,") == 0);
    CHECK(shot->SubShotsTriggered && g_killed);
    g_log[0] = 0;
    shot->Update();
    CHECK(std::strcmp(g_log, "move,orient,check,proper0,post,aware,moving,") == 0);
    // no sub-shots defined
    def->NumSubShots = 0; shot->SubShotsTriggered = false; g_log[0] = 0;
    shot->Update();
    CHECK(!shot->SubShotsTriggered);
''')
t('00704150',MK+TCS+'''
static int g_shotUpdates = 0, g_ownUpdates = 0, g_kills = 0; static bool g_baseResult = false;
bool CThingGameObject::WorldUpdate() { return g_baseResult; }
void CThingObject::WorldUpdateWeaponTrails() { ++g_ownUpdates; }
void CThing::Kill(bool now) { if (now) ++g_kills; }
void '''+S+'''Base::Update() { ++g_shotUpdates; }
''','''
    CTCCarryable* carryable = Raw<CTCCarryable>(); '''+S+'''Base* shot = Raw<'''+S+'''Base>();
    CEntry entries[2] = { CEntry(TCI_CARRYABLE, carryable), CEntry(TCI_SHOT_DEFINITION, shot) };
    CThingObject* object = Raw<CThingObject>(); SetComponents(object, entries, entries + 2);
    carryable->PCarryingTC = reinterpret_cast<CTCCarrying*>(carryable);
    object->Health = 10.0f; object->DiesOff = true; object->DieOffTimer = 2;
#define UPDATE() object->CThingObject::WorldUpdate()
    CHECK(!UPDATE() && object->DieOffTimer == 1 && g_ownUpdates == 1);                 // counts down
    Has(object, TCI_CARRYABLE, true);                                                  // carried: no countdown
    CHECK(!UPDATE() && object->DieOffTimer == 1);
    carryable->PCarryingTC = 0;
    CHECK(UPDATE() && object->DieOffTimer == 0 && g_kills == 1);                       // time up: killed
    object->DieOffTimer = 5; Has(object, TCI_SHOT_DEFINITION, true);                   // a shot: no countdown, the shot is updated
    CHECK(!UPDATE() && object->DieOffTimer == 5 && g_shotUpdates == 1);
    object->Health = 0.0f; CHECK(UPDATE() && g_kills == 2);                            // no health: killed
    g_baseResult = true; CHECK(UPDATE() && g_kills == 2);                              // the base has handled it
''')
PAR='''
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> CParameters;
template <class K, class V> NParticleEngine::CParticleUpdateParameters<K, V>::~CParticleUpdateParameters() { }
static int g_sets = 0, g_pushes = 0; static CTCDParticleEmitter* g_emitter = 0; static std::pair<unsigned long, C3DVector> g_last(0, C3DVector(0.0f, 0.0f, 0.0f));
void CTCDParticleEmitter::SetEmitterUpdateParameters(const CParameters& parameters)
{
    ++g_sets; g_emitter = this; CParameters& p = const_cast<CParameters&>(parameters);
    g_pushes = p.VectorParams._M_finish - p.VectorParams._M_start; if (g_pushes) g_last = p.VectorParams._M_start[0];
}
unsigned long __fastcall CCRC::Calc(unsigned long, const void* text, unsigned long length) { return length == 14 && std::memcmp(text, "MOVE_DIRECTION", 14) == 0 ? 0x1234 : 0; }
'''
t('007c2480',MK+PTR+TCS+PAR+'''
extern const float DELTA_NOTIONAL_ZERO = 1e-4f;
''','''
    CTCDParticleEmitter* emitter = Raw<CTCDParticleEmitter>(); CThing* effect = Raw<CThing>();
    Has(effect, TCI_PARTICLE_EMITTER, true); effect->PTCDriver = emitter;
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics;
    physics->Position = C3DVector(1.0f, 2.0f, 3.0f); physics->OldPosition = C3DVector(1.0f, 2.0f, 3.0f);
    '''+S+'''Base* shot = Raw<'''+S+'''Base>(); shot->ParentThing = thing;
#define UPDATE() shot->'''+S+'''Base::UpdateEffects()
    UPDATE();                                                   // no effect: nothing
    CHECK(g_sets == 0);
    Point(shot->PEffect, effect); UPDATE();                     // still (no movement): the parameters are sent
    CHECK(g_sets == 1 && g_emitter == emitter && g_pushes == 1 && g_last.first == 0x1234 && g_last.second.X == 0.0f);
    physics->Position = C3DVector(1.5f, 2.0f, 3.0f); UPDATE();  // moves by 0.5: skipped
    CHECK(g_sets == 1);
    physics->Position = C3DVector(1.0f + 1e-5f, 2.0f, 3.0f); UPDATE();   // a tiny movement: sent with it
    CHECK(g_sets == 2 && g_last.second.X > 0.0f);
    effect->Dead = 1; UPDATE();                                 // dead effect
    CHECK(g_sets == 2);
''')
t('007c25a0',MK+VT+TCS+STR+'''
CCharString::CCharString() { Text(*this) = ""; }
const CCharString& CCharString::operator=(const CCharString& other) { Text(*this) = Text(other); return *this; }
const CCharString& CCharString::operator=(const char* text) { Text(*this) = text; return *this; }
extern const CCharString SHOT_CREATION_DUMMY("SHOT_CREATION_DUMMY", -1);
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = reinterpret_cast<CBaseObjectPointer*>(item); }
'''+PAR+'''
static CThing* g_created = 0; static long g_createdType = 0; static const C3DVector g_position(5.0f, 6.0f, 7.0f); static const C3DVector g_facing(1.0f, 2.0f, 3.0f);
static bool g_dummy = false, g_helper = true; static CThing* g_attachedTo = 0; static long g_attachType = -1; static char g_attachName[32];
const C3DVector& CThing::GetPos() const { return g_position; }
CThing* __fastcall CTCDParticleEmitter::Create(long type, const C3DVector& position, bool) { g_createdType = position.X == 5.0f ? type : -1; return g_created; }
void CTCDParticleEmitter::AttachToThing(CThing& thing, long type, const CCharString& name, long, float) { g_attachedTo = &thing; g_attachType = type; std::strcpy(g_attachName, Text(name)); }
bool NGraphicAppearance::CTCGraphicAppearance::HasDummyObject(const CCharString&) const { return g_dummy; }
bool NGraphicAppearance::CTCGraphicAppearance::HasHelperPoint(const CCharString&) const { return g_helper; }
static const C3DVector* __fastcall GetFacingVector(void*, void*, C3DVector* result) { return result ? (*result = g_facing, result) : 0; }
''','''
    CTCDParticleEmitter* emitter = Raw<CTCDParticleEmitter>(); CThing* effect = Raw<CThing>();
    Has(effect, TCI_PARTICLE_EMITTER, true); effect->PTCDriver = emitter; g_created = effect;
    void* table[72] = { 0 }; table[70] = (void*)&GetFacingVector;   // slot 70 of CTCPhysicsBase
    CTCPhysicsBase* physics = Raw<CTCPhysicsBase>(); SetTable(physics, table);
    CThing* thing = Raw<CThing>(); thing->PhysicsTC = physics; thing->PTCGraphicAppearance = Raw<NGraphicAppearance::CTCGraphicAppearance>();
    CThingShotDef* def = Raw<CThingShotDef>(); def->AttachedContinuousEffect = 77; def->UseEndTimeLineOnContinousEffect = true;
    '''+S+'''Base* shot = Raw<'''+S+'''Base>(); shot->ParentThing = thing; shot->PShotDef.Object = def;
#define INIT() shot->'''+S+'''Base::InitAttachedEffects()
    INIT();
    CHECK(g_createdType == 77 && shot->PEffect.Get() == effect);
    CHECK(g_attachedTo == thing && g_attachType == (12 | 0x10) && std::strcmp(g_attachName, "weapon_pos_a") == 0);
    CHECK(g_sets == 1 && g_emitter == emitter && g_pushes == 1 && g_last.first == 0x1234 && g_last.second.Z == 3.0f);
    g_dummy = true; def->UseEndTimeLineOnContinousEffect = false; INIT();
    CHECK(g_attachType == 10 && std::strcmp(g_attachName, "SHOT_CREATION_DUMMY") == 0);
    g_dummy = false; g_helper = false; INIT();
    CHECK(g_attachType == 0x28 && g_attachName[0] == 0);
    effect->Dead = 1; shot->PEffect.SetPItem(0); g_attachType = -1; INIT();   // the effect is dead: not taken
    CHECK(shot->PEffect.Get() == 0 && g_attachType == -1);
    def->AttachedContinuousEffect = 0; g_createdType = 0; INIT();             // no effect in the definition
    CHECK(g_createdType == 0);
'''.replace('CHECK_POSITION','') )
