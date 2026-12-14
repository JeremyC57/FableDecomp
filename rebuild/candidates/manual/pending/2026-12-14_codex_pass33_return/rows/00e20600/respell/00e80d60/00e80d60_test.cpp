#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <new>
struct FishProbe;
#define private private: friend struct FishProbe; private
#define protected protected: friend struct FishProbe; protected
#define FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"
#define FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
#define FABLE_RETAIL_FISH_ORGANISER_CUTSCENE_PASS33
#include "engine/NScript_CV_FishingCompetitionScript.h"


#undef protected
#undef private

typedef NScript::CV_FishingCompetitionScript::CFishCompOrganiser Organiser;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CCountedPointer<Handle> Ref;
typedef std::map<CCharString,Handle> Cast;
typedef std::map<CCharString,CCharString> Arguments;
typedef std::_Rb_tree<CCharString,Cast::value_type,std::_Select1st<Cast::value_type>,std::less<CCharString>,std::allocator<Cast::value_type> > Tree;
typedef std::_Rb_tree<CCharString,Arguments::value_type,std::_Select1st<Arguments::value_type>,std::less<CCharString>,std::allocator<Arguments::value_type> > ArgTree;
typedef std::_Rb_tree_node<Cast::value_type> Node;
typedef std::_Rb_tree_node<Arguments::value_type> ArgNode;
namespace {
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* get(){return reinterpret_cast<T*>(data);}
};
Image<Organiser> entity;
Image<Handle> slots[2];
Image<Node> castRoot;
Image<ArgNode> argsRoot;
Handle* source[2];
Arguments* args;
Cast* actors;
const char* title;
int step, strings;
void* methods[372];
struct Game {void** methods;} game={methods};
const char* text(const CCharString& value){return *reinterpret_cast<const char* const*>(&value);}
void FABLE_FASTCALL camera(Game* g,void*,bool on) {
    assert(g==&game && step++==(on ? 4 : 6));
}
}
inline CCharString::CCharString(const char* s,long n):PStringData(0) {
    assert(n==-1);
    *reinterpret_cast<const char**>(this)=s;
    ++strings;
}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& other) {
    assert(step==1 || step==3);
    assert(this==slots[step/2].get() && &other==source[step/2]);
    ++step;
    return *this;
}
template<> inline void Tree::_M_erase(Node* root) {
    assert(root==castRoot.get() && _M_node_count==2 && step++==8);
}
#ifdef FABLE_TEST_FISH_CLEAR_OWNER
template<> inline void ArgTree::_M_erase(ArgNode* root) {
    assert(root==argsRoot.get() && _M_node_count==1 && step++==7);
}
#else
template<> inline void Arguments::clear(){assert(this==args && step++==7);}
#endif
struct FishProbe {
    static void fill(Cast& a) {
        a._M_t._M_header._M_data->_M_parent=castRoot.get();
        a._M_t._M_node_count=2;
    }
    static void run(int trial) {
        Organiser* o=entity.get();
        *reinterpret_cast<Game**>(entity.data+4)=&game;
        args=&o->csargs;
        args->_M_t._M_header._M_data=argsRoot.get();
        argsRoot.get()->_M_parent=argsRoot.get();
        args->_M_t._M_node_count=1;
        source[0]=&o->seh_Hero;
        source[1]=&o->seh_Organiser;
        CCPPointerInfo left(3,0,0),right(5,0,0);
        for (int j=0;j<2;++j) {
            Ref& a=*new(&source[j]->PImp) Ref;
            if(trial & (1<<j)) {
                a.Info=j ? &right : &left;
                a.Data=source[j];
            }
            Ref& b=*new(&slots[j].get()->PImp) Ref;
            if(trial & (4<<j)) {
                b.Info=j ? &left : &right;
                b.Data=source[1-j];
                ++b.Info->RefCount;
            }
        }
        step=0;
        title=trial&16 ? "Competition" : "Award";
        o->PlayCutscene(CCharString(title));
        assert(!strings && step==9);
#ifdef FABLE_TEST_FISH_CLEAR_OWNER
        assert(!args->_M_t._M_node_count && !argsRoot.get()->_M_parent);
#endif
        assert(left.RefCount==3+(trial&1) && right.RefCount==5+((trial>>1)&1));
        for(int j=0;j<2;++j) {
            slots[j].get()->PImp.~Ref();
            source[j]->PImp.~Ref();
        }
        assert(left.RefCount==3-(trial&1) && right.RefCount==5-((trial>>1)&1));
    }
    static void bind(){
        assert(&CBaseObject::operator= && &Tree::_M_erase);
#ifdef FABLE_TEST_FISH_CLEAR_OWNER
        assert(&ArgTree::_M_erase);
#endif
    }
};
template<> inline Handle& Cast::operator[](const CCharString& key){
    assert(step==0 || step==2);
    assert(!strcmp(text(key),step ? "FISH":"HERO"));
    if(step)assert(this==actors);
    else {actors=this;FishProbe::fill(*actors);}
    return *slots[(step++)/2].get();
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& name,Cast& characters,
        std::map<CCharString,bool>* flags,Arguments* values,bool setup,bool skippable) {
    assert(step++==5 && &characters==actors && !flags && values==args && !setup && skippable);
    assert(!strcmp(text(name),title));
    for (int j=0;j<2;++j) {
        Ref& ref=slots[j].get()->PImp;
        assert(ref.Info==source[j]->PImp.Info && ref.Data==source[j]->PImp.Data);
    }
}
int main() {
    methods[371]=(void*)camera;
    { CCharString label("HERO"); assert(!strcmp(text(label),"HERO")); }
    FishProbe::bind();
    assert(&Cast::operator[] && &RunCutsceneMacro && &Arguments::clear);
    for(int i=0;i<32;++i) FishProbe::run(i);
    puts("00e80d60_TEST PASS 32 cutscene, alias and counted assignment paths");
    return 0;
}
