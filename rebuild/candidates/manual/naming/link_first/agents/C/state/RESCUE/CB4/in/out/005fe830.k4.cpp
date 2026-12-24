
class CTCInventoryMap { friend void __fastcall Dest_val(void* self);
    void FindQuestsForActiveRegion();                        // 0x005FD0F0
    void FindTeleportsForActiveRegion();                     // 0x005FD1D0
};
void __fastcall Dest_val(void* self){ ((CTCInventoryMap*)self)->FindQuestsForActiveRegion(); ((CTCInventoryMap*)self)->FindTeleportsForActiveRegion(); }
