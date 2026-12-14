#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
static unsigned drops;
class CCharString {
public:
    unsigned key;
    ~CCharString();
};
CCharString::~CCharString() { ++drops; }
namespace std {
template<class K>struct less {};
template<class T>class allocator {};
template<class T>struct _Select1st {};
template<class T,class V>struct pair { T first; V second; };
template<class K,class V,class Key,class Compare,class A> class _Rb_tree {
public:
    void clear();
};
}
typedef std::pair<const CCharString,unsigned long> Entry;
typedef std::_Rb_tree<CCharString,Entry,std::_Select1st<Entry>,std::less<CCharString>,std::allocator<Entry> > Tree;
struct Node { bool red; Node* parent;Node* left;Node* right;unsigned key,handle; };
struct Layout {Node* head;unsigned size,compare;};
static Node* make(unsigned first,unsigned end,Node* parent)
{
    if(first==end) return 0;
    unsigned mid=(first+end)/2;
    Node* p=static_cast<Node*>(malloc(sizeof(Node)));
    p->parent=parent;p->red=(mid&1)!=0;p->key=mid;p->handle=mid*21;
    p->left=make(first,mid,p);p->right=make(mid+1,end,p);
    return p;
}
static void prepare(Layout& tree,Node& header,unsigned n)
{
    tree.head=&header;tree.size=n;tree.compare=713;
    header.parent=make(0,n,&header);header.left=header.right=&header;
    if(n) {
        header.left=header.right=header.parent;
        while(header.left->left) header.left=header.left->left;
        while(header.right->right) header.right=header.right->right;
    }
}
static void empty(const Layout& tree,Node& header,unsigned count)
{
    assert(tree.head==&header && tree.size==0 && tree.compare==713);
    assert(!header.parent && header.left==&header && header.right==&header && drops==count);
}

static unsigned calls,seq[32];
static void event(unsigned kind) { assert(calls<32);seq[calls++]=kind; }
template<class T> static unsigned addr(T p){return reinterpret_cast<unsigned>(p);}
static unsigned owner[160],actor[25],ui[1],engine[1],display[12],component[11],sound[1],managerSlots[27],engineSlots[77],soundSlots[47],slots[88];
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;
};
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(component);
class CASoundManager;
CASoundManager* PSoundManager;
class CUserProfileManager {
public:
    static CUserProfileManager& __fastcall Get();
    void CaptureBackBufferForUIBackground();
};
static CUserProfileManager user;
CUserProfileManager& CUserProfileManager::Get() {return user;}
void CUserProfileManager::CaptureBackBufferForUIBackground() { assert(this==&user);event(3); }
namespace NUISystem {
class CComponent;
class CManager {
public:
    static CManager* __fastcall GetInstance();
    static void __fastcall OnOpenMenus();
    CComponent* CreateComponent(const CCharString&,bool);
};
CManager* CManager::GetInstance(){return reinterpret_cast<CManager*>(ui);}
void CManager::OnOpenMenus(){event(1);}
}
static void __fastcall player(unsigned* self,void*,unsigned* thing)
{
    assert(self==ui && thing==actor);event(2);
}
static void __fastcall render(unsigned* self,void*,bool enable)
{
    assert(self==engine && !enable);event(4);
}
static void __fastcall fade(unsigned* self,void*,long channel,float level,float duration)
{
    assert(self==sound && level==0.0f && duration==500.0f);event(channel);
}
static void init(unsigned i)
{
    memset(owner,0x78,sizeof owner);calls=0;
    owner[0]=addr(slots);owner[1]=addr(actor);
    component[10]=addr(display);display[11]=addr(engine);
    ui[0]=addr(managerSlots);engine[0]=addr(engineSlots);sound[0]=addr(soundSlots);
    managerSlots[26]=addr(player);engineSlots[76]=addr(render);soundSlots[46]=addr(fade);
    PSoundManager=(i&1)?reinterpret_cast<CASoundManager*>(sound):0;
}

class CTCInventoryExperience {
public:
    virtual void OpenInventory();
};
static void __fastcall open(unsigned* self,void*,bool initial)
{
    assert(self==owner && initial);event(5);
}
int main()
{
    for(unsigned i=0;i<8192;++i) {
        init(i);slots[87]=addr(open);
        unsigned n=i%31,hero[9],stats[3]={i*93,i*74,0x80000000u-i};
        unsigned comps[6]={2,0,104,addr(hero),180,0};
        actor[11]=0x100;actor[17]=addr(comps);actor[18]=actor[19]=addr(comps+6);
        hero[5]=i*208;hero[6]=addr(stats);
        Layout& tree=*reinterpret_cast<Layout*>(owner+0x134/4);Node header;
        prepare(tree,header,n);drops=0;
        reinterpret_cast<CTCInventoryExperience*>(owner)->CTCInventoryExperience::OpenInventory();
        assert(calls==(PSoundManager?7u:5u) && seq[0]==1 && seq[1]==2 && seq[2]==3 && seq[3]==4 && seq[calls-1]==5);
        if(PSoundManager) assert(seq[4]==16 && seq[5]==128);
        else {
            assert(drops==0 && tree.size==n);
            reinterpret_cast<Tree*>(&tree)->clear();
        }
        empty(tree,header,n);
        assert(owner[0x254/4]==0 && owner[0x1ac/4]==hero[5]);
        assert(!memcmp(owner+0x1b0/4,stats,12));
    }
    puts("0056fad7_TEST PASS 8192 experience snapshot, render, sound and menu cases");
    return 0;
}
