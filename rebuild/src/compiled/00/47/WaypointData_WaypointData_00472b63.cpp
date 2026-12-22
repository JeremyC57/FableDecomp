// std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(size_type new_size) -- resize with a default-constructed layer
// Leaf: ?resize@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472B63, thiscall `ret 4`; size-optimised TU with a frame pointer.
// Identity: STLport 4.6 one-argument resize: the temporary stores the vftable 0x0123543C (RTTI NSpeechGainManager::CDialogueLayerDef) and goes to
//   resize(n, const T&) 0x00472B9D; called by CPersistContext::TransferVectorOfSubComponents<CDialogueLayerDef> 0x00472A8D.
// Shape: the temporary's constructor and destructor are expanded over a view of the def base, so the body is written out; an explicit
//   specialization (one body).
#pragma optimize("s", on)
#pragma optimize("y", off)

extern void* const WaypointApplyVtbl_0123543c[];    // 0x0123543c
extern void* const WaypointDestroyVtbl_01230ba0[];  // 0x01230ba0

// 0x40-byte stack temporary (a def object: the vtable stored after the constructor, 0x0123543C, is
// NSpeechGainManager::CDialogueLayerDef).  Its constructor call is the def base constructor
// CSubDefClassBase::CSubDefClassBase @ 0x0044C0C0; the local model of the base spans the whole
// 0x40-byte temporary, so no derived constructor is generated (VC7.1 would emit it as a COMDAT).
// head = inlined vptr slot; Destroy is a
// this-in-ecx member taking no stack args (masked callee).
class CSubDefClassBase { public:     // the def base; constructor @ 0x0044C0C0
    void* head;                 // +0x00  inlined vtable pointer slot
    char  pad[0x40 - 4];        // the rest of the 0x40-byte frame temporary
    CSubDefClassBase();         // lea ecx,[ebp-0x40]; call 0x0044C0C0
};

namespace NSpeechGainManager { class CDialogueLayerDef; }
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    void resize(unsigned int new_size, const T& x);     // 0x00472B9D
    void resize(unsigned int new_size);
};
}
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's destructor stand-in calls to the PDB destructor (T1 tracker;
//   target self rows' Leaf), as a qualified destructor call on a bodiless declaration (no layout; rulings r2/r3):
//   0x009FC550 ??1CResource@@UAE@XZ (was ?Destroy@WaypointTemp@@QAEXXZ)
class CResource { public: virtual ~CResource(); };
template <>
void std::vector<NSpeechGainManager::CDialogueLayerDef>::resize(unsigned int new_size)
{
    CSubDefClassBase def;       // lea ecx,[ebp-0x40]; call CSubDefClassBase::CSubDefClassBase

    def.head = (void*)WaypointApplyVtbl_0123543c;
    resize(new_size, reinterpret_cast<const NSpeechGainManager::CDialogueLayerDef&>(def));
    def.head = (void*)WaypointDestroyVtbl_01230ba0;
    reinterpret_cast<CResource*>(&def)->CResource::~CResource();
}
