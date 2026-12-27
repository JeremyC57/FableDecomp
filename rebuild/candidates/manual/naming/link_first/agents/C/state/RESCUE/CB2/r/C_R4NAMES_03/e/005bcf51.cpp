// public: void __thiscall NInventory::CTCInventoryBase::IncrementQuestPersistentRefCountForNonPersistentItems(void)
// Leaf: ?IncrementQuestPersistentRefCountForNonPersistentItems@CTCInventoryBase@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCF51.
// Name: as in the PDB name sets.
namespace NInventory {
class CTCInventoryBase { public:
    void IncrementQuestPersistentRefCountForNonPersistentItems();
protected:
    void UpdateNonQuestPersistentRefCountForItems(bool increment);   // 0x005BCA46
};
}

void NInventory::CTCInventoryBase::IncrementQuestPersistentRefCountForNonPersistentItems()
{
    UpdateNonQuestPersistentRefCountForItems(true);
}
