// CTCWound::~CTCWound() -- when the parent still has its texture-decal component, every remaining wound's four decal entries (wound/scar texture and bump) are deleted from it and the wound list is emptied from the back; then the list and the CTCBase base are destroyed
// Leaf: ??1CTCWound
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00757680, 217 bytes (+7 int3). __fastcall, `ret`. CTCWound vtable 0x012698B4 stored first.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020; CTCTextureDecal::DeleteDecal(long) 0x0070A430;
//          free 0x00BFEA14 (the list node); list<CTCWound::CWound>::~list 0x00758B00 (manifest "CGuiControlTreePane::
//          SortTreeRecursively" is propagated); CTCBase::~CTCBase 0x00686830 (manifest "~CChunkedFileChunk" is propagated).
// Shape: interface 0xE9 (CTCTextureDecal, bitset word 7 bit 9 -> `test ch,2` on +0x3C) fetched through the out-parameter
//        form into edi (esi pushed only on that path); `while (!Wounds.empty())` re-reads the sentinel each pass, the back
//        wound is reached as `Head->Prev->Value` (the value pointer formed after the first field load), each non-zero decal id
//        is deleted and zeroed through one shared zero register (ebx), the node is unlinked (next, prev) and freed. The list
//        destructor and the base destructor run out of line on `this` kept in ebp.
// Layout: CTCWound (PDB, 0x1C with a 12-byte list): ParentThing +0x04, LastFrameChanged +0x0C, Wounds +0x10 (retail STLport
//         list = one sentinel pointer); CWound (0x44): WoundTextureDecalEntryID +0x2c, WoundBumpDecalEntryID +0x30,
//         ScarTextureDecalEntryID +0x34, ScarBumpDecalEntryID +0x38; retail CThing bitset +0x20, interface map +0x44.
// GetInterface: the inline out-parameter lookup picks the entry with the end/hit ternary (`*out = (it == last || k <
//   it->type ? last : it)->component`), which loads the component straight into the register retail uses.
#define FABLE_RETAIL_CTCBASE
extern "C" void __cdecl free(void* block);       // 0x00BFEA14
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTextureDecal { public:
    void DeleteDecal(long entryID);             // 0x0070A430
};
struct CWound {
    unsigned char _pad_0x00[0x2c];              // Desc (CEntry), Duration
    long WoundTextureDecalEntryID;              // +0x2c
    long WoundBumpDecalEntryID;                 // +0x30
    long ScarTextureDecalEntryID;               // +0x34
    long ScarBumpDecalEntryID;                  // +0x38
    long MorphIndex;                            // +0x3c
    bool Dead;                                  // +0x40
    bool HadUpdate;                             // +0x41
};
struct CWoundList {                             // STLport list<CTCWound::CWound>: the sentinel node pointer only
    struct Node { Node* Next; Node* Prev; CWound Value; };
    Node* Head;
    bool empty() const { return Head->Next == Head; }
    CWound& back() const { return Head->Prev->Value; }
    void pop_back()
    {
        Node* pos = Head->Prev;
        Node* next = pos->Next;
        Node* prev = pos->Prev;
        prev->Next = next;
        next->Prev = prev;
        free(pos);
    }
    ~CWoundList();                              // 0x00758B00 (erases the remaining nodes, frees the sentinel)
};
class CTCWound : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCWound();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
 public:                     // vtable 0x012698B4
    unsigned long LastFrameChanged;             // +0x0c
    CWoundList    Wounds;                       // +0x10
};
CTCWound::~CTCWound()
{
    CTCTextureDecal* decal;
    if (ParentThing->GetTC(TCI_TEXTURE_DECAL, &decal)) {
        while (!Wounds.empty()) {
            CWound& wound = Wounds.back();
            if (wound.WoundTextureDecalEntryID) {
                decal->DeleteDecal(wound.WoundTextureDecalEntryID);
                wound.WoundTextureDecalEntryID = 0;
            }
            if (wound.WoundBumpDecalEntryID) {
                decal->DeleteDecal(wound.WoundBumpDecalEntryID);
                wound.WoundBumpDecalEntryID = 0;
            }
            if (wound.ScarTextureDecalEntryID) {
                decal->DeleteDecal(wound.ScarTextureDecalEntryID);
                wound.ScarTextureDecalEntryID = 0;
            }
            if (wound.ScarBumpDecalEntryID) {
                decal->DeleteDecal(wound.ScarBumpDecalEntryID);
                wound.ScarBumpDecalEntryID = 0;
            }
            Wounds.pop_back();
        }
    }
}