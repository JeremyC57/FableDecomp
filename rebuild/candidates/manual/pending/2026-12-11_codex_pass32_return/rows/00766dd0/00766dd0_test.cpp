#ifndef FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <map>
#include <string>
#include <vector>

typedef std::string CCharString;
struct C3DVector { float X,Y,Z; };
struct CThing;
template<class T> struct CIntelligentPointer {
    T* Ptr;
    mutable unsigned GetCalls;
    CIntelligentPointer(T* p=0):Ptr(p),GetCalls(0) {}
    T* Get() const { ++GetCalls;return Ptr; }
    T* operator->() const { return Ptr; }
};
#define IS_THING_ALIVE(pointer) ((pointer).Get() && !(pointer).Get()->Dead)
struct CTCSoundPlayer {
    unsigned Calls;
    CTCSoundPlayer():Calls(0) {}
    long PlayAttachedCriteria(const CCharString& name,int a,int b,int c,int d)
    { return name.empty()||a||b||c||d!=-1?-1:(long)++Calls; }
};
struct CTCDParticleEmitter {
    static CThing* Create(long,const C3DVector&,bool);
    CThing* Host;
    bool Valid;
    CTCDParticleEmitter():Host(0),Valid(false) {}
    void AttachToThing(CThing& host,int layer,const CCharString& socket,int index,float t)
    { Host=&host;Valid=layer==0x28&&socket=="tip"&&!index&&t==0; }
};
struct CThing {
    bool Sound,Projectile,Dead;
    C3DVector Position;
    CTCSoundPlayer Audio;
    CTCDParticleEmitter Emitter;
    CThing():Sound(false),Projectile(false),Dead(false) { Position.X=Position.Y=Position.Z=0; }
    bool HasTC(int id) const { return id==0x10?Sound:id==0x77?Projectile:id==0x4b; }
    bool GetTC(CTCSoundPlayer** out) { *out=&Audio;return Sound; }
    bool GetTC(CTCDParticleEmitter** out) { *out=&Emitter;return true; }
    const C3DVector& GetPos() const { return Position; }
};
CThing Effects[4];
CThing* CTCDParticleEmitter::Create(long id,const C3DVector& pos,bool flag)
{
    if(id<1||id>3||flag) return 0;
    Effects[id].Dead=false;Effects[id].Position=pos;return &Effects[id];
}
enum EObjectAugmentationType { OBJECT_AUGMENTATION_TYPE_FLAME=4,OBJECT_AUGMENTATION_TYPE_LIGHTNING=8 };
enum { TCI_SHOT_DEFINITION=0x77 };
struct CObjectAugmentationSoundSet {
    bool Played;
    long Handle;
    CCharString Sound;
    CObjectAugmentationSoundSet():Played(false),Handle(0),Sound("augment") {}
};
struct ParticleAndEndPoints {
    long PeriodicFrames,ParticleEffectID,ParticleEffectIDToBlendTo;
    CCharString StartPoint,EndPoint;
    ParticleAndEndPoints():PeriodicFrames(7),ParticleEffectID(11),ParticleEffectIDToBlendTo(4),StartPoint("start"),EndPoint("end") {}
};
struct AttackParticleAndEndPoints { CIntelligentPointer<CThing> ParticleEffect; };
struct AugmentDef {
    long FireAndLightningProjectileTrailEffect,FireProjectileTrailEffect,LightningProjectileTrailEffect;
    CCharString WeaponTrailAttachmentPoint;
    AugmentDef():FireAndLightningProjectileTrailEffect(3),FireProjectileTrailEffect(1),
         LightningProjectileTrailEffect(2),WeaponTrailAttachmentPoint("tip") {}
};
struct CTCObjectAugmentations {
    std::map<EObjectAugmentationType,CObjectAugmentationSoundSet> InitSounds,LoopingSounds;
    CThing* ParentThing;
    CIntelligentPointer<CThing> ProjectileTrailEffect;
    AugmentDef Definition;
    AugmentDef* PDef;
    bool InStrikeAction;
    long CurrentRunningAugEffectIndex,CurPeriod;
    unsigned long Augments,Starts;
    std::vector<CIntelligentPointer<CThing> > CurrentRunningAugEffect;
    std::vector<std::vector<ParticleAndEndPoints> > ParticleEffects;
    std::vector<std::vector<AttackParticleAndEndPoints> > AttackParticleEffects;
    explicit CTCObjectAugmentations(CThing& parent):ParentThing(&parent),PDef(&Definition),InStrikeAction(false),
        CurrentRunningAugEffectIndex(1),CurPeriod(0),Augments(12),Starts(0) {}
    bool HasCombinationOfAugmentations(unsigned mask) const { return (Augments&mask)==mask; }
    bool HasAugmentationOfType(unsigned mask) const { return (Augments&mask)!=0; }
    void AttemptToStartParticle(CIntelligentPointer<CThing>&,long type,long frames,const CCharString& start,const CCharString& end)
    { if(type==11&&frames==4&&start=="start"&&end=="end") ++Starts; }
    CThing& GetParentThing() { return *ParentThing; }
    void FrameUpdate();
};

#define FABLE_TEST_AUGMENTATION_MODEL
#define FABLE_RETAIL_ASSERT_ARM(condition) ((void)0)
#include "00766dd0.cpp"
int main()
{
    CThing thing,attack;
    thing.Projectile=true;
    CTCObjectAugmentations a(thing);
    a.InitSounds[OBJECT_AUGMENTATION_TYPE_FLAME];a.LoopingSounds[OBJECT_AUGMENTATION_TYPE_LIGHTNING];
    a.ParticleEffects.resize(2);a.ParticleEffects[0].resize(1);a.ParticleEffects[1].resize(1);
    a.AttackParticleEffects.resize(1);a.AttackParticleEffects[0].resize(1);
    a.AttackParticleEffects[0][0].ParticleEffect.Ptr=&attack;
    a.FrameUpdate();
    if(a.Starts!=1||a.CurPeriod!=7||a.CurrentRunningAugEffectIndex!=0||thing.Audio.Calls||
        a.ProjectileTrailEffect.Ptr!=&Effects[3]||Effects[3].Emitter.Host!=&thing||!Effects[3].Emitter.Valid||
        a.AttackParticleEffects[0][0].ParticleEffect.GetCalls!=2)
        return 1;
    thing.Sound=true;
    a.FrameUpdate();
    if(thing.Audio.Calls!=2||!a.InitSounds[OBJECT_AUGMENTATION_TYPE_FLAME].Played||!a.LoopingSounds[OBJECT_AUGMENTATION_TYPE_LIGHTNING].Played||a.CurPeriod!=6)
        return 2;
    a.ProjectileTrailEffect.Ptr->Dead=true;a.Augments=4;a.InStrikeAction=true;
    a.FrameUpdate();
    if(thing.Audio.Calls!=2||a.CurPeriod!=6||a.ProjectileTrailEffect.Ptr!=&Effects[1])
        return 3;
    a.ProjectileTrailEffect.Ptr->Dead=true;a.Augments=8;a.InStrikeAction=false;
    a.CurrentRunningAugEffect[0].Ptr=&attack;
    a.FrameUpdate();
    if(a.CurPeriod!=6||a.ProjectileTrailEffect.Ptr!=&Effects[2]||a.Starts!=1)
        return 4;
    puts("00766dd0_TEST PASS");
    return 0;
}

#else
#include <assert.h>
#include <stdio.h>
#include <string.h>

class CBaseObject {};
class CThing { public: const class C3DVector& GetPos() const; };
class C3DVector { public: float X,Y,Z; };
class CCharString { public: ~CCharString(); };
CCharString::~CCharString() {}
enum EObjectAugmentationType { Flame=4, Lightning=8 };
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject*);
    CBaseObject* item;
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer {};
class CTCObjectAugmentations {
public:
    virtual void FrameUpdate();
    bool HasCombinationOfAugmentations(EObjectAugmentationType) const;
    bool HasAugmentationOfType(EObjectAugmentationType) const;
private:
    void AttemptToStartParticle(CIntelligentPointer<CThing>&,long,long,const CCharString&,const CCharString&);
};
class CTCSoundPlayer {
public: unsigned long PlayAttachedCriteria(const CCharString&,bool,bool,bool,long);
};
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long,const C3DVector&,bool);
    void AttachToThing(CThing&,long,const CCharString&,long,float);
};

static unsigned long component[40],host[64],effect[64],old_effect[64],running_effect[64],def[40];
static unsigned long initial_header[8],loop_header[8],initial_sound[8],loop_sound[8];
static unsigned long host_tc[2],effect_tc[2],audio,emitter;
static unsigned long particles[2][2][5],particle_sets[2][3],attack_set[3],attack[2][6],running[2][2];
static unsigned long ordinary_vptr;
static unsigned mask, sound_calls, effect_calls, attach_calls, start_calls, attack_reads;
static unsigned expected_set, expected_id;
static C3DVector position={2,3,5};
static unsigned long word(const void* p) { return reinterpret_cast<unsigned long>(p); }
static unsigned char* bytes(void* p) { return static_cast<unsigned char*>(p); }
static CThing* thing(void* p) { return reinterpret_cast<CThing*>(p); }
CBaseIntelligentPointer::CBaseIntelligentPointer():item(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if (word(this)==word(&attack[0][4]) || word(this)==word(&attack[1][4])) ++attack_reads;
    return item;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { item=p; }
const C3DVector& CThing::GetPos() const { assert(word(this)==word(host));return position; }
bool CTCObjectAugmentations::HasCombinationOfAugmentations(EObjectAugmentationType t) const {
    assert(t==12);return (mask&3)==3;
}
bool CTCObjectAugmentations::HasAugmentationOfType(EObjectAugmentationType t) const {
    assert(t==Flame || t==Lightning);return (mask&(t==Flame?1:2))!=0;
}
unsigned long CTCSoundPlayer::PlayAttachedCriteria(const CCharString& name,bool a,bool b,bool c,long limit) {
    assert(word(this)==word(&audio) && !a && !b && !c && limit==-1);
    assert(word(&name)==word(initial_sound+6) || word(&name)==word(loop_sound+6));
    ++sound_calls;return word(&name)==word(initial_sound+6)?45:65;
}
CThing* __fastcall CTCDParticleEmitter::Create(long id,const C3DVector& where,bool flag) {
    assert(&where==&position && !flag && id==expected_id);++effect_calls;
    return mask&0x4000?0:thing(effect);
}
void CTCDParticleEmitter::AttachToThing(CThing& owner,long type,const CCharString& point,long index,float offset) {
    assert(word(this)==word(&emitter) && &owner==thing(host) && type==0x28 && index==0 && offset==0.0f);
    assert(word(&point)==word(def)+0x88);++attach_calls;
}
void CTCObjectAugmentations::AttemptToStartParticle(CIntelligentPointer<CThing>& output,long first,long second,
                                                     const CCharString& begin,const CCharString& end) {
    unsigned i=start_calls++; assert(i<2 && word(&output)==word(running[i]));
    unsigned long* p=particles[expected_set][i]; assert(first==p[2] && second==p[3]);
    assert(word(&begin)==word(p) && word(&end)==word(p+1));
}
namespace std {
template<class T> class allocator {};
template<class T,class A=allocator<T> > class vector {
public:
    T* start; T* finish; T* capacity;
    T* erase(T* first,T* last);
    void resize(unsigned int n);
    void _M_fill_insert(T* pos,unsigned n,const T&);
};
typedef CIntelligentPointer<CThing> Item;
template<> void vector<Item>::_M_fill_insert(Item* pos,unsigned n,const Item& sample) {
    assert(pos==finish && !sample.item && finish+n<=capacity);
    for (unsigned i=0;i<n;++i) { running[i][0]=ordinary_vptr;running[i][1]=0; }
    finish+=n;
}
#ifndef FABLE_TEST_LINK_CONTAINERS
template<> Item* vector<Item>::erase(Item* first,Item* last) {
    assert(first==start && last==finish); finish=first; return first;
}
template<> void vector<Item>::resize(unsigned n) {
    assert(!size_t(finish-start)); Item sample; _M_fill_insert(finish,n,sample);
}
#endif
}

static void sound_tree(unsigned long* header,unsigned long* node,bool played) {
    memset(header,0,8*sizeof(*header));memset(node,0,8*sizeof(*node));
    header[1]=header[2]=header[3]=word(node); node[1]=word(header); node[5]=played; node[7]=99;
}
int main()
{
    CIntelligentPointer<CThing> sample; memcpy(&ordinary_vptr,&sample,4);
    for (mask=0;mask<32768;++mask) {
        memset(component,0,sizeof(component)); memset(old_effect,0,sizeof(old_effect));
        memset(running_effect,0,sizeof(running_effect)); memset(effect,0,sizeof(effect)); memset(host,0,sizeof(host));
        sound_tree(initial_header,initial_sound,(mask&4)!=0);sound_tree(loop_header,loop_sound,(mask&8)!=0);
        component[8]=word(initial_header);component[11]=word(loop_header);
        component[1]=word(host); component[3]=word(def);
        host[8]=(mask&16)?(1U<<16):0;host[11]=(mask&32)?(1U<<23):0;
        host_tc[0]=16;host_tc[1]=word(&audio);host[17]=word(host_tc);host[18]=word(host_tc+2);
        effect_tc[0]=75;effect_tc[1]=word(&emitter);effect[10]=1U<<11;
        effect[17]=word(effect_tc);effect[18]=word(effect_tc+2);
        old_effect[0x90/4]=(mask&64)?0x100:0;
        const unsigned long old=(mask&128)?word(old_effect):0;
        memcpy(bytes(component)+0x69,&old,4);
        def[0x70/4]=11;def[0x74/4]=22;def[0x78/4]=33;
        const unsigned ids[]={0,11,22,33};expected_id=ids[mask&3];
        bool strike=(mask&256)!=0;bytes(component)[0x64]=strike;
        bool alive=(mask&512)!=0;running_effect[0x90/4]=alive?0:0x100;
        running[0][0]=running[1][0]=ordinary_vptr;running[0][1]=word(running_effect);running[1][1]=0;
        component[20]=word(running);component[21]=word(running+1);component[22]=word(running+2);
        unsigned period=(mask&1024)?2:0;component[24]=period;
        bool have_particles=(mask&2048)!=0;
        component[14]=word(particle_sets);component[15]=word(particle_sets+(have_particles?2:0));
        component[23]=(mask&4096)?1:0;expected_set=(component[23]+1)%2;
        for (unsigned j=0;j<2;++j) {
            particle_sets[j][0]=word(particles[j]);particle_sets[j][1]=word(particles[j]+2);
            for (unsigned i=0;i<2;++i) {
                particles[j][i][2]=100+10*j+i;particles[j][i][3]=150+10*j+i;particles[j][i][4]=7+j;
            }
        }
        bool have_attack=(mask&8192)!=0;component[17]=word(attack_set);component[18]=word(attack_set+(have_attack?3:0));
        attack_set[0]=word(attack);attack_set[1]=word(attack+2);
        attack[0][5]=word(old_effect);attack[1][5]=0;
        sound_calls=effect_calls=attach_calls=start_calls=attack_reads=0;
        reinterpret_cast<CTCObjectAugmentations*>(component)->CTCObjectAugmentations::FrameUpdate();
        assert(sound_calls==unsigned((mask&16) && !(mask&4))+unsigned((mask&16) && !(mask&8)));
        assert(initial_sound[7]==(((mask&16) && !(mask&4))?45:99));
        assert(loop_sound[7]==(((mask&16) && !(mask&8))?65:99));
        bool create=(mask&32) && (!old || (mask&64)) && expected_id;
        assert(effect_calls==unsigned(create) && attach_calls==unsigned(create && !(mask&0x4000)));
        unsigned long assigned;memcpy(&assigned,bytes(component)+0x69,4);
        assert(assigned==(create?(mask&0x4000?0:word(effect)):old));
        bool restart=!strike && !alive && !period && have_particles;
        assert(start_calls==(restart?2U:0U) && component[23]==(restart?expected_set:unsigned((mask&4096)!=0)));
        assert(component[24]==(restart?7+expected_set:((!strike && !alive && period)?period-1:period)));
        assert(attack_reads==(have_attack?3U:0U));
    }
    puts("00766dd0_TEST PASS");return 0;
}
#endif
