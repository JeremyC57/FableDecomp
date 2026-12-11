// 00766dd0 test: links the row object (?FrameUpdate@CTCObjectAugmentations@@UAEXXZ) against the stubs below and checks every
// branch over a 15-bit mask of the inputs.
// Coordinator fix (C32W, ruling R-HOSTMODEL, 2026-12-11): was two branches, `#ifndef FABLE_TEST_LINK_SUBJECT` (compiled the row
//   source over model types with FABLE_TEST_AUGMENTATION_MODEL; the row object never ran) and the link-subject branch. The repo
//   contract never defines FABLE_TEST_LINK_SUBJECT, so only the link-subject branch is kept, unconditionally.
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