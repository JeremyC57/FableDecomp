// CTCWound::FrameUpdate() -- update every wound against the parent's texture-decal component and erase the dead ones
// DRAFT, not compiled: only the two callee names change (CTCWound::CWound, reference argument).
// Leaf: ?FrameUpdate@CTCWound@@UAEXXZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00757760, 132 bytes (+12 int3). __fastcall, `ret`. CTCWound vtable 0x012698B4 slot 9.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020; CTCWound::CWound::Update(CTCTextureDecal*)
//          0x00757570; CTCWound::CWound::Kill(CTCTextureDecal*) 0x007573C0; free 0x00BFEA14 (the list node).
// Shape: interface 0xE9 (CTCTextureDecal, bitset word 7 bit 9 -> `test ch,2` on +0x3C) fetched into ebx; the wound list
//        is walked with end() re-read each pass; a dead wound is killed and erased through the inline STLport list erase
//        (next/prev relink, trivially destroyed CWound, node freed) which returns the next node.
// Layout: CTCWound (PDB, 0x1C with a 12-byte list): ParentThing +0x04, LastFrameChanged +0x0C, Wounds +0x10 (retail STLport
//         list = one sentinel pointer); CWound (0x44): Dead +0x40; retail CThing bitset +0x20, interface map +0x44.
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

extern "C" void __cdecl free(void* p);           // 0x00BFEA14
class CTCTextureDecal;
template <class T> struct CRetailList {          // STLport list: the sentinel node pointer only
    struct Node { Node* Next; Node* Prev; T Value; };
    Node* Head;
    Node* begin() const { return Head->Next; }
    Node* end() const { return Head; }
    Node* erase(Node* pos)
    {
        Node* next = pos->Next;
        Node* prev = pos->Prev;
        prev->Next = next;
        next->Prev = prev;
        free(pos);
        return next;
    }
};
class CTCWound { public:
    class CWound { public:
        unsigned char _pad_0x00[0x40];           // Desc (CEntry), Duration, decal entry IDs, MorphIndex
        bool Dead;                               // +0x40
        bool HadUpdate;                          // +0x41
        void Update(CTCTextureDecal& decals);    // 0x00757570
        void Kill(CTCTextureDecal& decals);      // 0x007573C0
    };
    virtual void v00();
    CThing* ParentThing;                         // +0x04
    unsigned char _pad_0x08[4];
    unsigned long LastFrameChanged;              // +0x0c
    CRetailList<CWound> Wounds;                  // +0x10
    virtual void FrameUpdate();
};
void CTCWound::FrameUpdate()
{
    CTCTextureDecal* decal;
    if (ParentThing->GetTC(TCI_TEXTURE_DECAL, &decal)) {
        for (CRetailList<CWound>::Node* it = Wounds.begin(); it != Wounds.end(); ) {
            it->Value.Update(*decal);
            if (it->Value.Dead) {
                it->Value.Kill(*decal);
                it = Wounds.erase(it);
            } else {
                it = it->Next;
            }
        }
    }
}