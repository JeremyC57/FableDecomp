#include <cstdio>
#include <cstdlib>
#include <cstring>

struct ComponentEntry { int key; void* value; };
struct FixtureThing {
    unsigned char prefix[0x2c];
    unsigned char presence;
    unsigned char suffix[0x17];
    ComponentEntry* begin;
    ComponentEntry* end;
    ComponentEntry* capacity;
};
struct FixtureTrigger {
    unsigned char prefix[0x18];
    bool activated;
};
struct Receptor {
    void** table;
    unsigned char base[8];
    bool activated;
    unsigned char alignment[3];
    FixtureThing** begin;
    FixtureThing** end;
    FixtureThing** capacity;
    int logic;
    bool timed;
    unsigned char padding[3];
    unsigned delay;
    unsigned lastFrame;
};
extern "C" {
    unsigned worldFrame;
    FixtureThing** __fastcall ScanOff(FixtureThing**, FixtureThing**, unsigned, const void*);
    FixtureThing** __fastcall ScanOn(FixtureThing**, FixtureThing**, unsigned, const void*);
    FixtureThing** __fastcall FindOff(FixtureThing**, FixtureThing**, unsigned);
    FixtureThing** __fastcall FindOn(FixtureThing**, FixtureThing**, unsigned);
    bool __fastcall Negate(const void*, void*, FixtureThing* const*);
    void __fastcall Frame(Receptor*, void*);
}
static unsigned calls[2];
static Receptor* receiver;
static void __fastcall activate(Receptor* self, void*) { if (self != receiver) std::abort(); ++calls[0]; }
static void __fastcall deactivate(Receptor* self, void*) { if (self != receiver) std::abort(); ++calls[1]; }
static unsigned checks;
static void require(bool ok) {
    if (!ok) { std::printf("failed at check %u\n",checks); std::exit(1); }
    ++checks;
}
int main() {
    FixtureThing things[16];
    FixtureTrigger triggers[16];
    ComponentEntry entries[16][7];
    FixtureThing* pointers[16];
    void* table[30] = {0};
    table[28] = reinterpret_cast<void*>(&activate);
    table[29] = reinterpret_cast<void*>(&deactivate);
    unsigned ranges = 0, frames = 0, tag = 0;
    for (unsigned seed=0; seed<128; ++seed) {
        unsigned rng=seed+1;
        for (unsigned i=0; i<16; ++i) {
            rng=1664525*rng+1013904223;
            std::memset(things+i,0,sizeof(things[i]));
            things[i].presence=0x40;
            const unsigned triggerIndex=(rng>>12)%7;
            const unsigned size=triggerIndex+1+(rng>>8)%(7-triggerIndex);
            for (unsigned j=0;j<size;++j) {
                entries[i][j].key=102+(int(j)-int(triggerIndex))*3;
                entries[i][j].value=j==triggerIndex?triggers+i:0;
            }
            things[i].begin=entries[i];
            things[i].end=entries[i]+size;
            things[i].capacity=entries[i]+7;
            pointers[i]=things+i;
            triggers[i].activated=seed<2 ? seed!=0 : (rng>>29)%2!=0;
            require(Negate(&tag,0,pointers+i)==!triggers[i].activated);
        }
        for (unsigned first=0; first<4; ++first) for (unsigned n=0;n<=12;++n) {
            FixtureThing** begin=pointers+first;
            FixtureThing** end=begin+n;
            FixtureThing** on=end;
            FixtureThing** off=end;
            for (unsigned i=0;i<n;++i) {
                if (triggers[first+i].activated) { if (on==end) on=begin+i; }
                else if (off==end) off=begin+i;
            }
            require(ScanOn(begin,end,0,&tag)==on);
            require(ScanOff(begin,end,0,&tag)==off);
            require(FindOn(begin,end,0)==on);
            require(FindOff(begin,end,0)==off);
            ++ranges;
            for (int logic=-1;logic<=5;++logic) for (unsigned mode=0; mode<8; ++mode) {
                Receptor r={0};
                r.table=table; r.activated=(mode&1)!=0; r.timed=(mode&2)!=0;
                r.begin=begin; r.end=end; r.capacity=pointers+16; r.logic=logic;
                r.lastFrame=0xfffffffdu; r.delay=4;
                worldFrame=r.lastFrame+r.delay+(mode>>2);
                receiver=&r; calls[0]=calls[1]=0; Frame(&r,0);
                const bool all=off==end, any=on!=end;
                bool expectActivate=n && !r.activated && ((logic==1 && all) || (logic==2 && any) || (logic==3 && !any) || (logic==4 && !all));
                bool expectDeactivate=n && r.activated && r.timed && !(mode&4);
                require(calls[0]==unsigned(expectActivate) && calls[1]==unsigned(expectDeactivate));
                require(r.begin==begin && r.end==end);
                ++frames;
            }
        }
    }
    std::printf("%u ranges, %u receptor updates, %u checks\n007f7ef0_TEST PASS\n",ranges,frames,checks);
    return 0;
}
