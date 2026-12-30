// Leaf: ?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z
// CThingManager::OnCreateClass(CThing& thing) -- class-observer hook: registers the new thing in the UID-to-thing map (insert of {UniqueID, &thing})
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005202F0, length 49 bytes.
// Callees: map<unsigned __int64, CThing*>::insert(const value_type&) @ 0x0052A200 (returns pair<iterator, bool>
// through the hidden pointer, `ret 8`; manifest "BinaryTree_Insert_WithComparator").
// The catalog name is the FableWin-style decoration ?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z
// (protected virtual void OnCreateClass(CClass&)); the observed class is CThing here (UniqueID,
// an unsigned __int64, at +0x18 as in the PDB). Layout: UIDToThingMap at +0x58 (PDB +0x6c).
// Shape: the 16-byte value_type temporary (key, pointer, pad) and the 8-byte insert result share
// a 0x18-byte frame; the result must be a non-POD (user constructors on the iterator) to come
// back through a hidden pointer; the pair is built by its constructor from the key and &thing.
#pragma pack(push, 4)                              // the __int64 after the vptr must not realign the class
class CThing;
namespace std { template <class T0> struct _Select1st; }
namespace std { template <class T0> struct less; }
namespace std { template <class T0> class allocator; }
namespace std { template <class T0, class T1, class T2, class T3, class T4> class _Rb_tree; }
namespace std { template <class T0, class T1> struct _Rb_tree_iterator; }
namespace std { template <class T0, class T1> struct pair; }
namespace std { template <class T0> struct _Nonconst_traits; }
class CThing { public:
    virtual void v00();
    unsigned char    _pad04[0x14];
    unsigned __int64 UniqueID;                     // +0x18
};
#pragma pack(pop)
struct SUIDNode;
struct SUIDMapIterator {
    SUIDNode* m_pNode;
    SUIDMapIterator() { }
};
namespace std { template <> struct pair<std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CThing*>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CThing*> > >, bool> {
    SUIDMapIterator first;
    bool            second;
}; }
namespace std { template <> struct pair<unsigned __int64 const, CThing*> {
    const unsigned __int64 first;
    CThing*                second;
    pair(const unsigned __int64& key, CThing* const& value) : first(key), second(value) { }
}; }
namespace std { template <> class _Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CThing*>, std::_Select1st<std::pair<unsigned __int64 const, CThing*> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CThing*> > > { public:
    unsigned char _body[0x10];
    std::pair<std::_Rb_tree_iterator<std::pair<unsigned __int64 const, CThing*>, std::_Nonconst_traits<std::pair<unsigned __int64 const, CThing*> > >, bool> insert_unique(const std::pair<unsigned __int64 const, CThing*>& value);   // 0x0052A200
}; }
class CClass;
class CThingManager { public:
    virtual void v00();
    unsigned char  _pad04[0x54];
    std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CThing*>, std::_Select1st<std::pair<unsigned __int64 const, CThing*> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CThing*> > > UIDToThingMap;                  // +0x58
protected:
    // N3 S1_LV1: ?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z (Ego_r + FableWin): protected virtual over the class observer's CClass&;
    // the thing is that object (offset 0), read through this row's CThing view.
    virtual void OnCreateClass(CClass& cls);
public:
};

void CThingManager::OnCreateClass(CClass& cls)
{
    CThing& thing = reinterpret_cast<CThing&>(cls);
    UIDToThingMap.insert_unique(std::pair<unsigned __int64 const, CThing*>(thing.UniqueID, &thing));
}