// The fixture drives the candidate's actual VC7.1 thiscall entry point. The UI
// objects expose only the slots used by the stock opener. Undeclared calls fail.
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct Obj { unsigned long w[128]; };
template<class T> T& at(Obj& o,int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&o)+offset);
}
template<class T> struct Vec { T* first;T* last;T* end; };
struct Handle { void** table; Obj* thing; };
struct Pair { long id; Obj* thing; };
Obj inv,game,display,engine,players,player,hero,parent,ui,gui,info,screen,sound,mouse,menu,child[9],building,centre,cards[3];
Obj* held[3];
Pair mapEntry; Obj* cardList[3]; Obj treeHeader,rootNode;
void* stateTable[125],*engineTable[77],*uiTable[28],*soundTable[47],*subTable[4],*mainTable[51],*observerTable[4],*handleTable[1];
unsigned flags,created,finds,observed,registered,positioned,built,assigned,faded,freed,stored,opens,setCategories,inits,cardQueries,installs,changes;
long cardCount,category;
bool firstScreen,secondScreen,guild,soundOn,treeActive;
int treeErases,screenQueries;
extern "C" { unsigned long unusedFixtureData[32]; Obj* gameGlobal=&game; Obj* guiGlobal=&gui; Obj* soundGlobal; }
extern "C" void __fastcall openPC(Obj*,void*);
extern "C" void __fastcall capture(Obj* self,void*) { assert(self==&inv); }
extern "C" void __fastcall scene(Obj* self,void*,bool enabled) { assert(self==&engine && !enabled); }
extern "C" Obj* __fastcall uiInstance() {return &ui;}
extern "C" Obj* __fastcall mainPlayer(Obj* self,void*) {assert(self==&players);return &player;}
extern "C" Obj* __fastcall creature(Obj* self,void*) {assert(self==&player);return &hero;}
extern "C" void __fastcall setPlayer(Obj* self,void*,Obj* who) {
    assert(self==&ui && who==(assigned ? &parent : &hero));++assigned;
}
extern "C" bool __fastcall inventoryScreen(Obj* self,void*) {
    assert(self==reinterpret_cast<Obj*>(inv.w+0x130/4));return screenQueries++ ? secondScreen : firstScreen;
}
extern "C" int __fastcall screenType(Obj* self,void*) { return self==&screen ? 3 : 8; }
extern "C" bool __fastcall validGuild(Obj* self,void*) {assert(self==&inv);return guild;}
extern "C" void __fastcall fade(Obj* self,void*,unsigned mask,float level,float duration) {
    const unsigned masks[]={16,64,128};assert(self==&sound && faded<3 && mask==masks[faded] && !level && duration==500);++faded;
}
extern "C" void __fastcall opened() {++opens;}
extern "C" Obj* __fastcall information(Obj* self,void*) {assert(self==&gui);return &info;}
extern "C" Obj* __fastcall current(Obj* self,void*) {assert(self==&info);return &screen;}
extern "C" void __fastcall selectScreen(Obj* self,void*,int type) {assert(self==&info && type==8);}
extern "C" void __fastcall initCards(Obj* self,void*) {assert(self==&inv);at<long>(*self,0x150)=cardCount;}
extern "C" long __fastcall getCat(Obj* self,void*) {assert(self==&inv);return category;}
extern "C" void __fastcall setCat(Obj* self,void*,long val) {assert(self==&inv && val==cardCount-1);++setCategories;}
extern "C" void __fastcall openBase(Obj* self,void*) {assert(self==&inv);++installs;}
extern "C" void __fastcall setInv(Obj* self,void*,Obj* value) {assert(self==&ui && value==&inv);}
extern "C" char** __fastcall textCtor(char** self,void*,char* txt,long len) {assert(len==-1);*self=txt;return self;}
extern "C" void __fastcall textDtor(char** self,void*) {*self=0;}
extern "C" Obj* __fastcall makeUI(Obj* self,void*,const char** name,bool flag) {
    assert(self==&ui && !flag && !strcmp(*name,created?"PC_QUESTS_SELECTION_MENU":"UI_MOUSE_POINTER"));
    return created++ ? &menu : &mouse;
}
extern "C" void __fastcall initUI(Obj* self,void*) {assert(self==(inits ? &menu : &mouse));++inits;}
static const char* names[]={"SCROLL_LIST_UP","SCROLL_DESCRIPTION_UP","SCROLL_LIST_DOWN","SCROLL_DESCRIPTION_DOWN","PC_UI_MAP_FRAME","PC_TITLE_QUEST_SELECTION","PC_DESCRIPTION_VIEWPORT","PC_BACK_CLICKABLE","PC_CLOSE_CLICKABLE"};
extern "C" Obj* __fastcall find(Obj* self,void*,const char* text) {
    assert(self==&menu && finds<9 && !strcmp(text,names[finds]));
    unsigned n=finds++;return n==4 || n==5 || (flags&(1<<n)) ? &child[n] : 0;
}
extern "C" void __fastcall observe(void* self,void*,int event) {
    assert(event==25);for (unsigned i=0;i<9;++i) if (self==child[i].w+1) {observed|=1<<i;return;}assert(false);
}
extern "C" void __fastcall registerChild(Obj* self,void*,void* observer) {
    assert(self==&ui);if (observer==child[7].w+1) registered|=128;else {assert(observer==child[8].w+1);registered|=256;}
}
extern "C" void __fastcall position(Obj* self,void*,Obj* target) {
    assert(self==&child[4] && target==&child[positioned ? 6:5]);++positioned;
}
extern "C" Obj* __fastcall getBuilding(Obj* self,void*) {
    assert(self==&inv);return flags&2 ? &building : 0;
}
extern "C" bool __fastcall getCards(Obj* self,void*,Vec<Handle>* dest) {
    assert(self==&centre);++cardQueries;
    int n=flags&4 ? 3 : 0;
    if (n) {
        dest->first=(Handle*)malloc(n*sizeof(Handle));dest->last=dest->end=dest->first+n;
        for (int i=0;i<n;++i) {dest->first[i].table=handleTable;dest->first[i].thing=cardList[i];}
    }
    return true;
}
extern "C" void* __fastcall handleRelease(Handle* self,void*,unsigned remove) {assert(!remove);++freed;return self;}
extern "C" Obj* __fastcall getItem(Handle* self,void*) {return self->thing;}
extern "C" void __fastcall eraseTree(void*,void*,Obj* node) {assert(node==&rootNode);++treeErases;}
extern "C" void* __fastcall eraseDisplay(Vec<Handle>* self,void*,Handle* first,Handle* last) {
    assert(self==&at<Vec<Handle> >(inv,0x178) && first==self->first && last==self->last);
    self->last=first;return first;
}
extern "C" void __fastcall addPtr(Vec<Obj*>* vec,void*,Obj** pos,Obj* const* value,const void*,unsigned count,bool atEnd) {
    assert(pos==vec->last && count==1 && atEnd);
    unsigned used=vec->first ? unsigned(vec->last-vec->first) : 0;
    Obj** data=(Obj**)realloc(vec->first,(used+3)*sizeof(Obj*));assert(data);
    data[used]=*value;vec->first=data;vec->last=data+used+1;vec->end=data+used+3;
}
extern "C" void __fastcall buildList(Obj* self,void*,Obj* parentArg,const Vec<Obj*>& quests,Obj* list,int type,Obj* frame) {
    assert(self==&inv && !parentArg && list==&menu && type==0 && !frame);++built;
    unsigned n=0;
    if ((flags&2) && !(flags&8) && (flags&4)) {
        for(int i=0;i<3;++i) if(cardList[i] && !at<unsigned char>(*cardList[i],0x91)) {
            assert(quests.first+n<quests.last && quests.first[n]==cardList[i]);++n;
        }
    }
    assert((n && quests.last==quests.first+n) || (!n && quests.first==quests.last));
}
extern "C" void __fastcall state(Obj* self,void*,int id) {assert(self==&menu && id==5);++changes;}
void setup() {
    mainTable[49]=(void*)&validGuild;subTable[2]=(void*)&screenType;subTable[3]=(void*)&inventoryScreen;
    engineTable[76]=(void*)&scene;uiTable[26]=(void*)&setPlayer;uiTable[17]=(void*)&setInv;uiTable[2]=(void*)&registerChild;
    soundTable[46]=(void*)&fade;stateTable[3]=(void*)&find;stateTable[43]=(void*)&initUI;
    stateTable[48]=(void*)&state;stateTable[124]=(void*)&position;observerTable[3]=(void*)&observe;
    handleTable[0]=(void*)&handleRelease;
    at<Obj*>(game,0x28)=&display;at<Obj*>(display,0x2c)=&engine;at<void**>(engine,0)=engineTable;
    at<Obj*>(game,0x1c)=&players;at<void**>(ui,0)=uiTable;at<void**>(screen,0)=subTable;
    at<void**>(sound,0)=soundTable;at<void**>(mouse,0)=at<void**>(menu,0)=stateTable;
    for (unsigned c=0;c<9;++c) {at<void**>(child[c],0)=stateTable;at<void**>(child[c],4)=observerTable;}
    mapEntry.id=106;mapEntry.thing=&centre;at<unsigned long>(building,0x2c)=0x400;
    Vec<Pair>& map=at<Vec<Pair> >(building,0x44);
    map.first=&mapEntry;map.last=map.end=&mapEntry+1;
}
void scenario(unsigned f,unsigned categoryVariant) {
    flags=f; memset(&inv,0,sizeof(inv));
    firstScreen=(f&1)!=0;secondScreen=categoryVariant&1;guild=f&16;soundOn=f&32;treeActive=f&64;
    soundGlobal=soundOn ? &sound : 0;
    at<Obj*>(inv,4)=&parent;at<void**>(inv,0)=mainTable;at<void**>(inv,0x130)=subTable;
    at<float>(inv,0x184)=17.5f;
    at<Obj*>(inv,0x16c)=&treeHeader;at<Obj*>(treeHeader,4)=&rootNode;at<unsigned>(inv,0x170)=treeActive ? 1 : 0;
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
    Obj* ownedNode=treeActive ? static_cast<Obj*>(calloc(1,sizeof(Obj))) : 0;
    at<Obj*>(treeHeader,4)=ownedNode;
#endif
    cardCount=long(categoryVariant%3);category=long(categoryVariant/2)-1;
    at<unsigned char>(building,0x91)=bool(f&8);
    cardList[0]=0;cardList[1]=&cards[1];cardList[2]=&cards[2];at<unsigned char>(cards[1],0x91)=bool(f&16);
    created=finds=observed=registered=positioned=built=assigned=faded=freed=stored=opens=setCategories=inits=cardQueries=installs=changes=0;
    treeErases=screenQueries=0;
    Vec<Obj*>& components=at<Vec<Obj*> >(inv,0x0c);
    if (!(f&256)) {
        components.first=components.last=(Obj**)malloc(4*sizeof(Obj*));
        components.end=components.first+4;
    }
    openPC(&inv,0);
    assert(installs==1 && assigned==(firstScreen?1:2) && screenQueries==2);
    assert(opens==!firstScreen && faded==(!firstScreen && soundOn ? 3:0));
    assert(at<float>(inv,0x184)==0 && at<bool>(inv,0x14c)==guild && at<bool>(inv,0x157)==firstScreen);
    assert(at<long>(inv,0x168)==(firstScreen?-1:3) && setCategories==(cardCount>0 && category>cardCount-1));
    if (secondScreen) assert(!created && !finds && !built && !changes && components.first==components.last);
    else {
        assert(created==2 && finds==9 && inits==2 && changes==1 && built==1);
        assert(observed==(f&0x18f) && registered==(f&0x180) && positioned==1+bool(f&64));
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
        assert(treeErases==0 && at<unsigned>(inv,0x170)==0);
        if(treeActive) assert(!at<Obj*>(treeHeader,4) && at<Obj*>(treeHeader,8)==&treeHeader && at<Obj*>(treeHeader,12)==&treeHeader);
#else
        assert(treeErases==treeActive && at<unsigned>(inv,0x170)==0);
#endif
        assert(cardQueries==((f&2) && !(f&8)) && freed==(cardQueries && (f&4)?3:0));
        assert(components.last==components.first+2 && components.first[0]==&menu && components.first[1]==&mouse);
    }
#ifdef FABLE_TEST_REAL_QUEST_CONTAINERS
    if (secondScreen) free(ownedNode);
#endif
    free(components.first);
}
int main() {
    setup();
    for(unsigned bits=0;bits<512;++bits)
        for(unsigned variant=0;variant<8;++variant) scenario(bits,variant);
    puts("4096 quest menu scenarios");
    puts("006224c0_TEST PASS");
}
extern "C" void __fastcall addComponent(Vec<Obj*>* vec,void* d,Obj** pos,Obj* const* value,const void* tag,unsigned count,bool end) {
    addPtr(vec,d,pos,value,tag,count,end);
}
