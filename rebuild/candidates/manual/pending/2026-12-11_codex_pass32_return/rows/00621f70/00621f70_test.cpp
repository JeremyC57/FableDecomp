// Test the production quest-selection ABI against independent inventory, UI
// and camera services. The executable also links the original STL tree owners.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static unsigned currentCase;
#undef assert
#define assert(condition) do { if (!(condition)) { std::printf("case %u line %d: %s\n",currentCase,__LINE__,#condition); std::fflush(stdout); std::abort(); } } while (0)

struct Object { unsigned long word[128]; };
template<class T> T& field(Object& object, int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&object)+offset);
}
template<class T> struct Vector { T* first; T* last; T* end; };
struct ComponentEntry { long type; Object* component; };
struct Handle { void** table; Object* item; };
struct Counted { Object* item; void* info; };
struct Pos { float x,y,z; };
struct Node { unsigned colour; Node* parent; Node* left; Node* right; Object* key; Object* value; };
struct Map { Node* header; unsigned count; unsigned char compare; };

static Object inventory,building,centre,questManager,world,searchTools,hero,door,physics,camera,manager;
static Object things[4],cards[4],entries[4],lastChild[4];
static ComponentEntry components[5];
static Handle handles[5]; static void* handleTable[1];
static void* inventoryTable[96],*cameraTable[24],*physicsTable[90],*menuTable[100],*childTable[100];
static Counted children[4][2]; static Vector<Counted> childVectors[4];
static Pos heroPosition,doorPosition;
static Node header; static Node* allocated[4];
static unsigned flags,orientation,chosen,layout,cardsRead,lookups,activations,featActivations,strings,stringsDestroyed;
static unsigned removed,reset,turned,checked,menuRemovals,disabled,closed,refreshed,releases,searches,childQueries;
extern "C" { Object* questSingleton=&questManager; unsigned long unusedFixtureData[64]; }
extern "C" void __fastcall takeQuest(Object*,void*,long);
static int indexOf(Object* thing, Object* array) {
    for(int i=0;i<4;++i) if(thing==array+i) return i;
    assert(false);return -1;
}
extern "C" Object* __fastcall getBuilding(Object* self,void*) {
    assert(self==&inventory);
    return lookups++ && (flags&8) ? 0 : &building;
}
extern "C" bool __fastcall getCards(Object* self,void*,Vector<Handle>* result) {
    assert(self==&centre && result->first==0 && result->last==0 && result->end==0);
    ++cardsRead;
    unsigned n=flags&1 ? 0 : 5;
    if(n) {
        result->first=(Handle*)malloc(n*sizeof(Handle));assert(result->first);
        result->last=result->end=result->first+n;
        memcpy(result->first,handles,n*sizeof(Handle));
    }
    return n!=0;
}
extern "C" Object* __fastcall getItem(Handle* ptr,void*) { return ptr->item; }
extern "C" void* __fastcall releaseItem(Handle* ptr,void*,unsigned destroy) {
    assert(!destroy && ptr->table==handleTable);++releases;return ptr;
}
extern "C" bool __fastcall feat(Object* self,void*,Object* thing) {
    assert(self==&questManager && thing==things+chosen && (flags&16));
    ++featActivations;++activations;return !(flags&32);
}
extern "C" bool __fastcall quest(Object* self,void*,Object* thing,bool load) {
    assert(self==&questManager && thing==things+chosen && !(flags&16) && !load);
    ++activations;return !(flags&32);
}
extern "C" void __fastcall removeQuest(Object* self,void*,Object* thing) {
    assert(self==&centre && thing==things+chosen && !(flags&8));++removed;
}
extern "C" char** __fastcall stringInit(char** self,void*,char* value,long length) {
    assert(length==-1 && !strcmp(value,"GuildDoors"));*self=value;++strings;return self;
}
extern "C" char** __fastcall stringCopy(char** self,void*,char* const* value) {
    assert(!strcmp(*value,"GuildDoors"));*self=*value;++strings;return self;
}
extern "C" void __fastcall destroyString(char** self,void*) {
    assert(!strcmp(*self,"GuildDoors"));*self=0;++stringsDestroyed;
}
extern "C" Object* __fastcall getWorld(Object* self,void*) { assert(self==&inventory);return &world; }
extern "C" bool __fastcall firstThing(Object* search,void*,const char** filter,Object** out) {
    assert(search==&searchTools && !strcmp(*filter,"GuildDoors") && !*out);
    ++searches;if(flags&64) return false;
    *out=&door;return true;
}
extern "C" Pos* __fastcall position(Object* self,void*) {
    assert(self==&door || self==&hero);return self==&door ? &doorPosition : &heroPosition;
}
extern "C" void __fastcall facing(Object* self,void*,float angle) {
    assert(self==&physics && fabs(angle-orientation*0.125f)<0.00001);++turned;
}
extern "C" bool __fastcall cameraManager(Object* self,void*,Object** out) {
    assert(self==&camera && !*out);*out=&manager;return true;
}
extern "C" void __fastcall resetCamera(Object* self,void*) { assert(self==&manager);++reset; }
extern "C" bool __fastcall available(Object* self,void*,Object* card) {
    int i=indexOf(card,cards);
    assert(self==&inventory && !(checked&(1u<<i)));checked|=1u<<i;
    return ((i+orientation)%4)==0;
}
extern "C" Vector<Counted>* __fastcall getChildren(Object* self,void*) {
    int i=indexOf(self,entries);++childQueries;return childVectors+i;
}
extern "C" int __fastcall type(Object* self,void*) {int i=indexOf(self,lastChild);return ((i+layout)%3) ? 8:6;}
extern "C" void __fastcall removeChild(Object* self,void*,unsigned long index) {
    int i=indexOf(self,entries);Vector<Counted>& v=childVectors[i];
    assert(v.last==v.first+index+1 && v.last!=v.first);--v.last;menuRemovals|=1u<<i;
}
extern "C" void __fastcall unavailable(Object* self,void*) {
    int i=indexOf(self,entries);assert(menuRemovals&(1u<<i));disabled|=1u<<i;
}
extern "C" void __fastcall closeEvent(Object* self,void*) {assert(self==&inventory);++closed;}
extern "C" void __fastcall initialise(Object* self,void*) {assert(self==&inventory);++refreshed;}

static void attach(Object& thing,ComponentEntry& e,long type,Object* tc) {
    Vector<ComponentEntry>& v=field<Vector<ComponentEntry> >(thing,0x44);
    e.type=type;e.component=tc;v.first=&e;v.last=v.end=&e+1;
    field<unsigned long>(thing,0x2c)=1ul<<(type-96);
}
static void setup() {
    handleTable[0]=(void*)&releaseItem;
    inventoryTable[32]=(void*)&closeEvent;cameraTable[9]=(void*)&cameraManager;physicsTable[66]=(void*)&facing;
    menuTable[53]=(void*)&getChildren;menuTable[64]=(void*)&removeChild;menuTable[92]=(void*)&unavailable;
    childTable[65]=(void*)&type;
    field<void**>(inventory,0)=inventoryTable;field<Object*>(inventory,4)=&hero;
    field<void**>(camera,0)=cameraTable;field<void**>(physics,0)=physicsTable;
    field<Object*>(hero,0x60)=&physics;field<Object*>(world,0x20)=&searchTools;field<Object*>(world,0x34)=&camera;
    attach(building,components[4],106,&centre);
    for(int i=0;i<4;++i) {
        field<void**>(entries[i],0)=menuTable;field<void**>(lastChild[i],0)=childTable;
        children[i][0].item=children[i][1].item=lastChild+i;
    }
    for(int j=0;j<5;++j) handles[j].table=handleTable;
}
static unsigned makeMap() {
    unsigned mask=layout==0 ? 0 : layout==1 ? (1u<<chosen) : layout==2 ? 7u : (1u<<((chosen+1)%3));
    memset(&header,0,sizeof(header));header.left=header.right=&header;
    Map& m=field<Map>(inventory,0x16c);m.header=&header;m.count=0;
    for(unsigned i=0;i<3;++i) {
        allocated[i]=0;
        if(mask&(1u<<i)) {
            Node* n=allocated[i]=(Node*)calloc(1,sizeof(Node));assert(n);
            n->key=things+i;n->value=entries+i;n->colour=1;++m.count;
            n->parent=&header;header.parent=header.left=header.right=n;
        }
    }
    if(mask==7) {
        Node* root=allocated[1];header.parent=root;header.left=allocated[0];header.right=allocated[2];
        root->left=allocated[0];root->right=allocated[2];root->left->colour=root->right->colour=0;
        root->left->parent=root->right->parent=root;
    }
    return mask;
}
static void runCase(unsigned variant) {
    currentCase=variant;
    flags=variant&127;orientation=(variant>>7)&7;chosen=(variant>>10)%3;layout=(variant>>12)&3;
    cardsRead=lookups=activations=featActivations=strings=stringsDestroyed=removed=reset=turned=0;
    checked=menuRemovals=disabled=closed=refreshed=releases=searches=childQueries=0;
    for(unsigned i=0;i<4;++i) {
        attach(things[i],components[i],108,cards+i);
        field<unsigned short>(things[i],0x8c)=static_cast<unsigned short>(100+i);
        field<unsigned char>(things[i],0x91)=i==3;
        field<long>(cards[i],0x14)=flags&16 ? 3 : -1;
        Vector<Counted>& v=childVectors[i];v.first=children[i];v.last=v.end=v.first+(i+orientation)%3;
    }
    if(flags&4) field<unsigned long>(things[chosen],0x2c)=0;
    handles[0].item=0;handles[1].item=things+3;handles[2].item=things+((chosen+1)%3);
    handles[3].item=things+chosen;handles[4].item=things+chosen;
    static const long x[]={0,1,1,1,0,-1,-1,-1}, y[]={1,1,0,-1,-1,-1,0,1};
    heroPosition.x=3;heroPosition.y=6;heroPosition.z=-9;
    doorPosition.x=3+x[orientation];doorPosition.y=6+y[orientation];doorPosition.z=4;
    unsigned mask=makeMap(),bit=1u<<chosen;
    takeQuest(&inventory,0,(flags&2) ? 2048 : 100+chosen);
    bool found=(flags&7)==0,success=found && !(flags&32);
    assert(cardsRead==1 && releases==(flags&1 ? 0u:5u));
    assert(activations==found && featActivations==(found && (flags&16)));
    assert(lookups==1+unsigned(success) && removed==(success && !(flags&8)));
    assert(searches==success && strings==2*unsigned(success) && stringsDestroyed==strings);
    assert(turned==(success && !(flags&64)) && reset==turned);
    unsigned remaining=success ? mask&~bit : mask;
    assert(checked==(success ? remaining:0) && refreshed==success && closed==(success && !remaining));
    unsigned expect=0,queries=0,count=0;
    for(unsigned j=0;j<3;++j) if(remaining&(1u<<j)) {
        ++count;
        if(success && (j+orientation)%4) {
            ++queries;
            if((j+orientation)%3) {++queries;if((j+layout)%3) expect|=1u<<j;}
        }
        free(allocated[j]);
    }
    assert(field<Map>(inventory,0x16c).count==count && disabled==expect && menuRemovals==expect && childQueries==queries);
}
int main() {
    setup();
    for(unsigned i=0;i<16384;++i) runCase(i);
    std::puts("16384 quest activation, camera and menu cases");
    std::puts("00621f70_TEST PASS");
}
