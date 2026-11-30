#pragma optimize("y", off)
#pragma optimize("s", on)
// Leaf: ?AssignThingSwappingPC@CTCInventory@@QAEXJKJPAVCComponent@NUISystem@@0@Z
// NF553 (2026-11-30; R489-3 self retype, class-type family on a forward declaration only): the two component parameters are
//   NUISystem::CComponent* (Ego_r.pdb / FableWin.pdb ?AssignThingSwappingPC@CTCInventory@@QAEXJKJPAVCComponent@NUISystem@@0@Z, which the
//   table binds here from 0x0041E6D3); was the global stand-in struct CComponent (?..@@QAEXJKJPAUCComponent@@0@Z). The row never reaches
//   into the type (it forwards the pointers to AssignThingPC). Bytes unchanged.
// CTCInventory::AssignThingSwappingPC(long item, unsigned long slot, long previousSlot, CComponent* component, CComponent* previousComponent) -- assigns an item to a quick-access slot and moves the slot's previous item to another slot
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00584EDC, length 57 bytes; size-optimised TU with a frame pointer
// (`optimize("y",off)` + `("s",on)`, `pop ebp`).
// Callees: CTCInventory::AssignThingPC(long, unsigned long, CComponent*) 0x00584B86 (twice).
// Ego_r PDB: ?AssignThingSwappingPC@CTCInventory@@QAEXJKJPAVCComponent@@0@Z (manifest: long, ulong, long,
// CComponent*, CComponent*).
// Retail layout: QuickAccessItems is the 12-byte {first,last,end} vector<long> at +0x148 (PDB header +0x168),
// so `this` is modelled locally.
// Shape: `ret 14h`; the slot's previous item is read into a named local (edi) between pushing the first call's
// arguments (VC interleaves the load with the right-to-left pushes); the second assignment only runs for a
// non-empty previous item.
struct CLongVector {
    long* first;                                     // +0x00
    long* last;                                      // +0x04
    long* end_of_storage;                            // +0x08
    long& operator[](unsigned long n) { return first[n]; }
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00584B86 ?AssignThingPC@CTCInventory@@QAEXJKPAVCComponent@NUISystem@@@Z (was ?AssignThingPC@CTCInventory@@QAEXJKPAUCComponent@@@Z)
namespace NUISystem { class CComponent; }
class CTCInventory { public:
    unsigned char _pad_0x000[0x148];
    CLongVector   QuickAccessItems;                  // +0x148 (PDB +0x168)
    void AssignThingPC(long, unsigned long, NUISystem::CComponent*);   // 0x00584B86
    void AssignThingSwappingPC(long item, unsigned long slot, long previousSlot, NUISystem::CComponent* component, NUISystem::CComponent* previousComponent);
};

void CTCInventory::AssignThingSwappingPC(long item, unsigned long slot, long previousSlot, NUISystem::CComponent* component, NUISystem::CComponent* previousComponent)
{
    long previousItem = QuickAccessItems[slot];
    AssignThingPC(item, slot, component);
    if (previousItem)
        AssignThingPC(previousItem, previousSlot, previousComponent);
}