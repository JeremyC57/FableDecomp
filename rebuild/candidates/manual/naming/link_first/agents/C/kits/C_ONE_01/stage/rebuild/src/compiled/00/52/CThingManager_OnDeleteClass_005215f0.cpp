// Leaf: ?OnDeleteClass@CThingManager@@MAEXAAVCClass@@@Z
// CThingManager::OnDeleteClass(CThing& thing) -- class-observer hook: erases the thing's UniqueID from the UID-to-thing map
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005215F0, length 38 bytes (CThingManager vtable slot 3).
// Callees: map<unsigned __int64, CThing*>::erase(const unsigned __int64&) @ 0x0052AFB0 (`ret 4`, count dropped;
// manifest "BinaryTree_DeleteNode_Chain").
// The catalog name is the FableWin-style decoration ?OnDeleteClass@CThingManager@@MAEXAAVCClass@@@Z;
// the observed class is CThing (UniqueID, unsigned __int64, at +0x18). UIDToThingMap at +0x58.
// Shape: the key is copied into an 8-byte frame temporary before its address is passed: the id
// comes from an inline accessor returning it BY VALUE (a direct member reference would pass
// &thing.UniqueID without a copy).
#pragma pack(push, 4)                              // the __int64 after the vptr must not realign the class
namespace std { template <class T0, class T1, class T2, class T3, class T4> class _Rb_tree; }
namespace std { template <class T0> class allocator; }
namespace std { template <class T0> struct less; }
namespace std { template <class T0> struct _Select1st; }
namespace std { template <class T0, class T1> struct pair; }
class CThing { public:
    virtual void v00();
    unsigned char    _pad04[0x14];
    unsigned __int64 UniqueID;                     // +0x18
    unsigned __int64 GetUniqueID() const { return UniqueID; }
};
#pragma pack(pop)
// Scaffolding: the row's container model, spelled as the instance that Fable.exe calls.
namespace std {
template <> class _Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CThing*>, std::_Select1st<std::pair<unsigned __int64 const, CThing*> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CThing*> > > { public:
    unsigned char _body[0x10];
    unsigned int erase(unsigned __int64 const&);   // 0x0052AFB0
};
}
typedef std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CThing*>, std::_Select1st<std::pair<unsigned __int64 const, CThing*> >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CThing*> > > CUIDToThingMap;
class CClass;
class CThingManager { public:
    virtual void v00();
    unsigned char  _pad04[0x54];
    CUIDToThingMap UIDToThingMap;                  // +0x58
protected:
    // N3 S1_LV1: ?OnDeleteClass@CThingManager@@MAEXAAVCClass@@@Z (Ego_r + FableWin): protected virtual over the class observer's CClass&;
    // the thing is that object (offset 0), read through this row's CThing view.
    virtual void OnDeleteClass(CClass& cls);
public:
};

void CThingManager::OnDeleteClass(CClass& cls)
{
    CThing& thing = reinterpret_cast<CThing&>(cls);
    UIDToThingMap.erase(thing.GetUniqueID());
}
