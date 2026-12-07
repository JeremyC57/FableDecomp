// Behaviour test for CTCInventoryItem::GetMaxNumberOfItems() const (0x005D9050): the def's MaxNumberItems (+0x40) read through a by-value
// def-pointer copy (add-ref, read, release; the release deletes through virtual slot 1 when the count reaches zero).
#include <stdio.h>
struct CDefPointee { virtual void Slot0() {} virtual void Destroy() { ++Deleted; } long RefCount; static int Deleted; };
int CDefPointee::Deleted = 0;
struct CInventoryItemDef : CDefPointee { char Pad[0x40 - 8]; long MaxNumberItems; };
template <class T> struct CDefPointer { T* Object;
    CDefPointer(const CDefPointer& o) : Object(o.Object) { if (Object) ++Object->RefCount; }
    ~CDefPointer() { if (--Object->RefCount == 0) Object->Destroy(); }
    T* operator->() const { return Object; } };
struct CTCInventoryItem { void* Vptr; void* Parent; long Pad; CDefPointer<CInventoryItemDef> PDef;
    long GetMaxNumberOfItems() const { CDefPointer<CInventoryItemDef> definition(PDef); return definition->MaxNumberItems; } };
int main()
{
    CInventoryItemDef def; def.RefCount = 5; def.MaxNumberItems = 42;
    CTCInventoryItem* item = (CTCInventoryItem*)new char[sizeof(CTCInventoryItem)]; item->PDef.Object = &def;
    if ((char*)&def.MaxNumberItems - (char*)&def != 0x40 || (char*)&item->PDef - (char*)item != 0x0C) { printf("FAIL\n"); return 1; }
    if (item->GetMaxNumberOfItems() != 42 || def.RefCount != 5 || CDefPointee::Deleted != 0) { printf("FAIL\n"); return 1; }
    def.RefCount = 0; def.MaxNumberItems = 7;
    if (item->GetMaxNumberOfItems() != 7 || CDefPointee::Deleted != 1) { printf("FAIL\n"); return 1; }
    printf("PARITY_OK\n");
    return 0;
}
