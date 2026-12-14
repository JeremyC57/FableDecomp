#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    class CQuestInfoElementMiniGameBar {
    public: virtual bool Update();
    };
};
}
typedef NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar Mini;
static unsigned tested,asked,characters;
static int which;
static bool held;
class CCharString {
public:
    const char* text;
    CCharString(const char* s,long n):text(s){assert(n==-1 && !characters++);}
    ~CCharString(){assert(characters--==1);}
};
static void stringLife() { CCharString s("",-1); }
class CTCInventory {
public:
    bool IsButtonHeldForExpression(const CCharString& s)const {
        assert(!asked++ && characters==1);
        assert(!strcmp(s.text,which==3 ? "EXPRESSION_PICKPOCKET" : "EXPRESSION_PICKLOCK"));
        return held;
    }
};
namespace std {
template<unsigned N> class bitset {
public:
    unsigned bits[(N+31)/32];
    bool test(unsigned j) const {assert(j==17 && !tested++);return (bits[j/32]&(1u<<(j%32)))!=0;}
};
}
struct Pair { int key; CTCInventory* value; };
class CThingPlayerCreature {
public:
    unsigned padding[8];
    std::bitset<274> used;
    Pair *first,*last,*limit;
    unsigned char rest[80];
};
static CThingPlayerCreature* activePlayer;
class CPlayer {
public:
    CThingPlayerCreature* GetPControlledCreature() const {return activePlayer;}
};
class CPlayerManager {
public:
    CPlayer player;
    CPlayer& GetMainPlayer() {return player;}
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
public:
    unsigned pad[7];
    CPlayerManager* manager;
    void set() {PMainGameComponent=this;}
};
CMainGameComponent* CMainGameComponent::PMainGameComponent;
static void checkUpdate() {
    CMainGameComponent main;
    CPlayerManager players;
    main.manager=&players;
    main.set();
    assert(&CPlayerManager::GetMainPlayer && &CPlayer::GetPControlledCreature);
    assert(&CTCInventory::IsButtonHeldForExpression && &std::bitset<274>::test);
    assert(&stringLife);
    CThingPlayerCreature player;
    CTCInventory inventory;
    Pair entries[5]={{3,0},{10,0},{17,&inventory},{26,0},{68,0}};
    for(unsigned i=0;i<8192;++i) {
        bool up=(i&1)!=0,dead=(i&2)!=0,has=(i&4)!=0;
        held=(i&8)!=0;
        activePlayer=(i&16)?0:&player;
        which=(i>>5)%9;
        memset(&player,0,sizeof player);
        player.rest[65]=dead?1:0;
        player.used.bits[0]=has?1u<<17:1u<<19;
        player.first=entries+((i>>9)%3);
        player.last=entries+3+((i>>11)%3);
        player.limit=entries+5;
        unsigned words[16]={0};
        words[7]=which;
        words[11]=up;
        words[12]=83;
        Mini* mini=(Mini*)words;
        tested=asked=0;
        assert(mini->Mini::Update());
        bool check=up && activePlayer && !dead;
        bool query=check && has && (which==3 || which==4);
        assert(tested==check && asked==query && !characters);
        assert(words[11]==(unsigned)(up && (!query || held)));
        assert(words[7]==(unsigned)which && words[12]==83);
    }
}

int main() { checkUpdate(); puts("0064a568_TEST PASS 8192"); return 0; }
