// Behaviour test for 0x00810C20, list<pair<CIntelligentPointer<CThing>, long>>::insert. It links the row's object.
// Before every place of a list of 0 to 3 nodes a new node of 0x14 bytes is put in; the chain is right in both directions, the new pointer is a user of the thing, and the place of the new node is returned.
#include <cstdio>
#include <cstring>

class CBaseObject { };
class CBaseIntelligentPointer { public:                      // the engine's four functions; here a pointer counts itself at its object
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject* item);
    CBaseObject* Item;
};
static CBaseObject g_object[8]; static int g_users[8], g_live;
static void Count(CBaseObject* o, int by) { if (o) g_users[o - g_object] += by; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Count(Item, -1); Item = 0; --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Count(item, 1); Count(Item, -1); Item = item; }

static int g_nodes; static unsigned int g_size;
#include <cstdlib>
class CThing;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { };
struct Plain { CBaseIntelligentPointer first; long second; };
struct Node { Node *Next, *Prev; Plain Data; };
namespace std {
template <class A, class B> struct pair;
template <class T> class allocator { };
template <class T> struct _Nonconst_traits;
template <class T, class C> struct _List_iterator { Node* At; _List_iterator(Node* at) : At(at) { } _List_iterator(const _List_iterator& o) : At(o.At) { } };
template <class T, class A> class list { public: typedef _List_iterator<T, _Nonconst_traits<T> > iterator; iterator insert(iterator position, const T& value); Node* Head; };
}
typedef std::pair<CIntelligentPointer<CThing>, long> Value;
typedef std::list<Value, std::allocator<Value> > List;
#define CHECK(x) if (!(x)) { std::printf("00810c20_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    if (sizeof(Node) != 0x14) return 3;
    for (int n = 0; n <= 3; ++n) for (int at = 0; at <= n; ++at) for (int object = -1; object < 3; ++object) {
        static Node node[4]; int i, live;                    // node 3 is the head
        Node* chain[6]; for (i = 0; i < n; ++i) chain[i] = &node[i]; chain[n] = &node[3];
        for (i = 0; i <= n; ++i) { chain[i]->Next = chain[(i + 1) % (n + 1)]; chain[i]->Prev = chain[(i + n) % (n + 1)]; }
        List list; list.Head = &node[3]; Plain value; value.first.SetPItem(object < 0 ? 0 : &g_object[object]); value.second = 1000 + at; live = g_live;
        Node* made = list.insert(List::iterator(chain[at]), *(const Value*)&value).At;
        CHECK(made != 0 && made != chain[at] && made->Data.first.Item == value.first.Item && made->Data.second == 1000 + at && g_live == live + 1)
        if (object >= 0) CHECK(g_users[object] == 2)
        for (i = n; i >= at; --i) chain[i + 1] = chain[i]; chain[at] = made;
        for (i = 0; i <= n + 1; ++i) CHECK(chain[i]->Next == chain[(i + 1) % (n + 2)] && chain[i]->Prev == chain[(i + n + 1) % (n + 2)])
        CHECK(list.Head == &node[3])
        made->Data.first.CBaseIntelligentPointer::~CBaseIntelligentPointer(); std::free(made);
    }
    std::printf("00810c20_TEST PASS\n");
    return 0;
}
