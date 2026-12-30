// CGameCameraManager::PreparePendingMode(CDefPointer<const CCameraModeDef> def) -- look up the registered initialiser for the def's camera mode, let it allocate the mode for this manager, and make that the pending mode; the by-value def pointer is released on the way out
// Leaf: ?PreparePendingMode@CGameCameraManager@@AAEXV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00698840, length 105 bytes (+ int3 padding). `ret 4`.
// Callees: map<EMode, CCountedPointer<CBaseInit> >::find @ 0x0069CF90 (catalog "TreeNode_FindLowerBound"; iterator returned through a
// hidden pointer, key by reference), CBaseInit::AllocMain(CGameCameraManager*, CDefPointer<const CCameraModeDef>&) @ 0x0084D270 (landed),
// CCountedPointer<NCameraModes::CBase>::Reset(CBase*) @ 0x0069C2F0 (landed; on PendingMode), the def's virtual slot 1 (Destroy).
// Layout: retail CGameCameraManager as the landed SetCameraManagerDef 0x0069A850 (PendingMode +0xa0) with RegisteredModes at +0x138
// (PDB +0x150; 12-byte retail containers); the def's mode at +0x3c; a map node holds the key at +0x10 and the value's object at +0x14.
// Shape: the key is a frame local (bound to find's reference); the iterator is a named local (re-read from its frame slot; chaining off the call
// uses the returned eax); the by-value CDefPointer destructor is the landed GetDef family's ReleaseTemporary (`add eax,4` adjusted base,
// stored count forwarded to the test, def kept in ecx for the virtual call).
class CGameCameraManager;

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF        // the by-value argument's release: the count through a reference (add eax,4)
#include "engine/CDefPointer.h"
namespace NCameraModes { enum EMode; }
class CCameraModeDef : public CDefPointeeBase { public:
    unsigned char _pad1c[0x20];
    NCameraModes::EMode Mode;                    // +0x3c NCameraModes::EMode
};

#include "engine/NCameraModes_CBase.h"       // complete: DeleteData 0x0056C0F0 calls its virtual destructor

namespace NCameraModes {
class CBaseInit { public:
    CBase* AllocMain(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def) const;   // 0x0084D270
};
}

struct SCountBlock;
#include "engine/CCountedPointer.h"

namespace NCameraModes { enum EMode; }
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL
#include "stlport/fable_map.h"
typedef std::pair<const NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > CModeMapEntry;
typedef std::_Rb_tree<NCameraModes::EMode, CModeMapEntry, std::_Select1st<CModeMapEntry>, std::less<NCameraModes::EMode>, std::allocator<CModeMapEntry> > CModeMap;
typedef std::_Rb_tree_iterator<CModeMapEntry, std::_Nonconst_traits<CModeMapEntry> > CModeMapIterator;

class CGameCameraManager { public:
    void*         __vftable;                                  // +0x00
    unsigned char _pad04[0x9c];                               // +0x04
    CCountedPointer<NCameraModes::CBase> PendingMode;         // +0xa0
    unsigned char _pada8[0x90];                               // +0xa8
    CModeMap      RegisteredModes;                            // +0x138
private:
    void PreparePendingMode(CDefPointer<const CCameraModeDef> def);
};

void CGameCameraManager::PreparePendingMode(CDefPointer<const CCameraModeDef> def)
{
    NCameraModes::EMode mode = def->Mode;
    CModeMapIterator it = RegisteredModes.find(mode);
    PendingMode.Reset(it->second->AllocMain(*this, def));
}
