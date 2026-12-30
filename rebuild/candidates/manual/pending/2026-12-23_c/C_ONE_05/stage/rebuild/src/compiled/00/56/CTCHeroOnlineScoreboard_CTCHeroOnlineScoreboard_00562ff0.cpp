// CTCHeroOnlineScoreboard::~CTCHeroOnlineScoreboard() -- unregister from the global TC list, then destroy the members in reverse (downloaded clan scoreboard map, clan member list, selected clan, clan list, session id, activity table, local scoreboard and picture cache maps, the HTTP connection), then the CTCBase base
// Leaf: ??1CTCHeroOnlineScoreboard@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00562FF0, 320 bytes, `ret`. Called from the deleting destructor 0x0056A743; vtable 0x0124DB34
//   (CTCHeroOnlineScoreboard, rtti-vtables.tsv).
// Label correction: catalogued as ~CPatchTesselationEdgeStrip (propagated); the vtable store pins CTCHeroOnlineScoreboard.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0 (the body), the three map `_M_erase` instantiations 0x00569A80 (+0x44),
//   0x00566110 (+0x1C), 0x00567980 (+0x10), the two list `clear` instantiations 0x00566E10 (+0x40) and 0x00566DC0 (+0x38),
//   ~CWideString 0x0099B510, ~CCharString 0x0099EAE0, the `/Gr` range destroy 0x00567350 (`__fastcall`, first in ecx, last in
//   edx, the `__false_type` tag by const reference), LHNetworkLib::LHHttp2::~LHHttp2 0x008410D0, operator delete 0x00BFE9BC,
//   free 0x00BFEA14 (STLport node/header/storage), CTCBase::~CTCBase 0x00686830. All the catalogue labels on these callees
//   are propagated names of other classes.
// Layout: the landed ctor 0x00562EC0 (PDB CTCHeroOnlineScoreboard with 12-byte retail maps/vectors and 4-byte lists).
// Shape: STLport 4.x container destructors inline: _Rb_tree::clear() (count test, `_M_erase(root)`, leftmost / root /
//   rightmost / count reset through the re-read header) then the header deallocate; list: out-of-line clear, then the
//   sentinel free; vector: `__destroy_aux(first, last, __false_type())` then the storage free; scoped_ptr: `delete px`.
//   The `__false_type` temporary is the top byte of the `push ecx` frame word.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
class CThing;

class CCharString { public:
    void* PStringData;
    ~CCharString();                                     // 0x0099EAE0
};
class CWideString { public:
    void* PStringData;
    ~CWideString();                                     // 0x0099B510
};

namespace std {
struct __false_type { __false_type() {} };
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator first, _ForwardIterator last, const __false_type&);   // 0x00567350 for CActivity*
}

template <class P> struct CAllocProxy {                 // STLport _STLP_alloc_proxy<P, ...> over an empty allocator
    P _M_data;
    void deallocate(P p) { if (p) free(p); }
};
template <class T> struct CVectorBase {                 // STLport _Vector_base, 12 bytes
    T*              _M_start;
    T*              _M_finish;
    CAllocProxy<T*> _M_end_of_storage;
    ~CVectorBase() { _M_end_of_storage.deallocate(_M_start); }
};
template <class T> struct vector : CVectorBase<T> {
    ~vector() { std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type()); }
};

struct SRbTreeNodeBase {                                // STLport _Rb_tree_node_base
    bool             _M_color;                          // +0x00
    SRbTreeNodeBase* _M_parent;                         // +0x04
    SRbTreeNodeBase* _M_left;                           // +0x08
    SRbTreeNodeBase* _M_right;                          // +0x0c
};
template <int SIZE> struct CTreeBase {                  // STLport _Rb_tree_base: the header in an alloc proxy
    CAllocProxy<SRbTreeNodeBase*> _M_header;
    ~CTreeBase() { _M_header.deallocate(_M_header._M_data); }
};
struct SLess { };
template <int SIZE> struct SMember;                     // node size -> the member's container, below
template <int SIZE> struct CMap : CTreeBase<SIZE> {     // map<...> (_Rb_tree), 12 bytes
    unsigned long _M_node_count;
    SLess         _M_key_compare;
    void clear()
    {
        if (_M_node_count != 0) {
            ((typename SMember<SIZE>::Tree*)this)->_M_erase((std::_Rb_tree_node<typename SMember<SIZE>::Value>*)this->_M_header._M_data->_M_parent);
            this->_M_header._M_data->_M_left = this->_M_header._M_data;
            this->_M_header._M_data->_M_parent = 0;
            this->_M_header._M_data->_M_right = this->_M_header._M_data;
            _M_node_count = 0;
        }
    }
    ~CMap() { clear(); }
};

struct SListNodeBase {                                  // STLport _List_node_base
    SListNodeBase* _M_next;
    SListNodeBase* _M_prev;
};
template <int SIZE> struct CList {                      // STLport list (_List_base: the sentinel in an alloc proxy), 4 bytes
    CAllocProxy<SListNodeBase*> _M_node;
    ~CList()
    {
        ((typename SMember<SIZE>::List*)this)->clear();   // out of line, one per list
        _M_node.deallocate(_M_node._M_data);
    }
};

namespace LHNetworkLib {
class LHHttp2 { public:
    ~LHHttp2();                                         // 0x008410D0
};
}
struct CHttpScopedPtr {                                 // scoped_ptr<LHNetworkLib::LHHttp2>
    LHNetworkLib::LHHttp2* px;
    ~CHttpScopedPtr() { delete px; }
};


struct CComponent;

class CTCHeroOnlineScoreboard : public CTCBase {   // vtable 0x0124DB34
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCHeroOnlineScoreboard();
    virtual bool HasFrameUpdate() const;
    virtual void GlobalUpdate(bool);
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
public:
    class CActivity { unsigned char _body[0x10]; };
    enum EOnlineScoreboardActivity { };
    class CClanInfo;
    class CClanMember;
    CHttpScopedPtr    PHttp;                            // +0x0c
    CMap<0x1c>        PictureCache;                     // +0x10 map<long, CCountedPointer<CTexture> >
    CMap<0x18>        LocalScoreboard;                  // +0x1c map<EOnlineScoreboardActivity, float>
    vector<CActivity> ActivityInfo;                     // +0x28
    CCharString       SessionID;                        // +0x34
    CList<0x1c>       MyClans;                          // +0x38 list<CClanInfo>
    CWideString       SelectedClan;                     // +0x3c
    CList<0x14>       ClanMembers;                      // +0x40 list<CClanMember>
    CMap<0x20>        DownloadedClanScoreboard;         // +0x44 map<EOnlineScoreboardActivity, vector<pair<float, CWideString> > >
    long              ScoreboardState;                  // +0x50
    long              TaskState;                        // +0x54
    CComponent*       PScoreboardScreen;                // +0x58
    CComponent*       PClanMenuEntry;                   // +0x5c
    CComponent*       PConnectingMessage;               // +0x60
    CComponent*       PConnectingMessage1;              // +0x64
};

class CTexture; template <class T> class CCountedPointer;
// The callee with its own name, declared without a layout; the call below goes to it through a cast.
namespace std { template <class T> class allocator; template <class T> struct less; template <class T> struct _Select1st; template <class T1, class T2> struct pair; template <class T, class A> class vector;
template <class V> struct _Rb_tree_node; template <class K, class V, class S, class C, class A> class _Rb_tree; }
typedef std::pair<const long, CCountedPointer<CTexture> > CPictureTreeValue;
typedef std::_Rb_tree<long, CPictureTreeValue, std::_Select1st<CPictureTreeValue>, std::less<long>, std::allocator<CPictureTreeValue> > CPictureTree;
namespace std { template <> class _Rb_tree<long, CPictureTreeValue, _Select1st<CPictureTreeValue>, less<long>, allocator<CPictureTreeValue> > {
    friend struct ::CMap<0x1c>;
    void _M_erase(_Rb_tree_node<CPictureTreeValue>* x);   // 0x00567980
}; }
typedef std::pair<const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float > CLocalScoreTreeValue;
typedef std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, CLocalScoreTreeValue, std::_Select1st<CLocalScoreTreeValue>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<CLocalScoreTreeValue> > CLocalScoreTree;
namespace std { template <> class _Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, CLocalScoreTreeValue, _Select1st<CLocalScoreTreeValue>, less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, allocator<CLocalScoreTreeValue> > {
    friend struct ::CMap<0x18>;
    void _M_erase(_Rb_tree_node<CLocalScoreTreeValue>* x);   // 0x00566110
}; }
typedef std::pair<const CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, std::vector<std::pair<float, CWideString>, std::allocator<std::pair<float, CWideString> > > > CScoreboardTreeValue;
typedef std::_Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, CScoreboardTreeValue, std::_Select1st<CScoreboardTreeValue>, std::less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, std::allocator<CScoreboardTreeValue> > CScoreboardTree;
namespace std { template <> class _Rb_tree<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, CScoreboardTreeValue, _Select1st<CScoreboardTreeValue>, less<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity>, allocator<CScoreboardTreeValue> > {
    friend struct ::CMap<0x20>;
    void _M_erase(_Rb_tree_node<CScoreboardTreeValue>* x);   // 0x00569A80
}; }
namespace std { template <class T, class A> class _List_base;
template <> class _List_base<CTCHeroOnlineScoreboard::CClanInfo, allocator<CTCHeroOnlineScoreboard::CClanInfo> > { public: void clear(); };       // 0x00566DC0
template <> class _List_base<CTCHeroOnlineScoreboard::CClanMember, allocator<CTCHeroOnlineScoreboard::CClanMember> > { public: void clear(); }; }   // 0x00566E10
template <int SIZE> struct SMember;                     // node size -> the member's container
template <> struct SMember<0x1c> { typedef CPictureTree Tree; typedef CPictureTreeValue Value; typedef std::_List_base<CTCHeroOnlineScoreboard::CClanInfo, std::allocator<CTCHeroOnlineScoreboard::CClanInfo> > List; };
template <> struct SMember<0x18> { typedef CLocalScoreTree Tree; typedef CLocalScoreTreeValue Value; };
template <> struct SMember<0x20> { typedef CScoreboardTree Tree; typedef CScoreboardTreeValue Value; };
template <> struct SMember<0x14> { typedef std::_List_base<CTCHeroOnlineScoreboard::CClanMember, std::allocator<CTCHeroOnlineScoreboard::CClanMember> > List; };

CTCHeroOnlineScoreboard::~CTCHeroOnlineScoreboard()
{
    RemoveFromGlobalTCs();
}