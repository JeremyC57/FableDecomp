// CTCInventoryExperience::ProcessInventoryInputUp() -- screen 0: base handling; spending: step the stat indicator down (the previous value) and refresh
// Leaf: ?ProcessInventoryInputUp@CTCInventoryExperience@@UAEXXZ
// Retail 0x0056EC8C, 63 bytes (vtable 0x0124F11C slot 38; base slot 38 = NInventory::CTCInventoryBase::ProcessInventoryInputUp
// 0x005BDD8C).
// Shape: a two-case `switch (InventorySelectionState)` (+0x1C) lowered to `sub eax,0 ; je ; dec eax ; jne`.
//  case 0: tail-jump to the base handler.
//  case 1: DecrementStatIndicator 0x0056E5DE, then UpdateMenuDisplayList 0x005BC58C (thiscall, three
//          arguments: &MenuDisplayListExperienceItem (+0x208), statIndicatorPos (+0x1BC),
//          statIndicatorMax (+0x1C0); retail's body there is an empty `ret 0Ch`), then the virtual
//          slot 29 refresh (`jmp [eax+74h]` = UpdateMenuScrollButtonsItem, 0x0056EF2D for this class).
// Name: base vtable slots 38 / 39 are NInventory::CTCInventoryBase::ProcessInventoryInputUp 0x005BDD8C (previous category /
// item) and ...Down 0x005BDDB8 (next); Ego_r.exe defines every class's Up before its Down (base 0x006206D3 / 0x00620703,
// CTCInventoryExperience 0x005E45D8 (64 bytes) / 0x005E4618 (62 bytes) against retail 0x0056EC8C (63) / 0x0056ECCB (61)) and retail keeps that order with Up in slot 38 in every inventory
// vtable; each override tail-jumps to the base handler of its own slot. The earlier Up/Down names of this pair were swapped.
// Retail offsets (the PDB header is 0x44..0x50 bytes wider ahead of these: 16-byte containers).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
namespace NUISystem { class CComponent; class CList; }
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)

// engine/CTCInventoryExperience.h does not declare DecrementStatIndicator 0x0056E5DE; its base comes from the shared header.
class CTCInventoryExperience : public NInventory::CTCInventoryBase {   // RTTI .?AVCTCInventoryExperience@@, vtable 0x0124F11C
public:
    unsigned char _pad_base[0x1BC - sizeof(NInventory::CTCInventoryBase)];
    long statIndicatorPos;                      // +0x1BC
    long statIndicatorMax;                      // +0x1C0
    unsigned char _pad_1c4[0x44];
    std::vector<long> MenuDisplayListExperienceItem;  // +0x208
    void DecrementStatIndicator();              // 0x0056E5DE
    virtual void ProcessInventoryInputUp();     // slot 38 (0x0056EC8C)
    virtual void ProcessInventoryInputDown();   // slot 39 (0x0056ECCB)
};
FABLE_STATIC_ASSERT(offsetof(CTCInventoryExperience, MenuDisplayListExperienceItem) == 0x208);

void CTCInventoryExperience::ProcessInventoryInputUp()
{
    switch (InventorySelectionState) {
    case INVENTORY_SELECTION_STATE_CATEGORIES:
        CTCInventoryBase::ProcessInventoryInputUp();
        break;
    case INVENTORY_SELECTION_STATE_ITEMS:
        DecrementStatIndicator();
        UpdateMenuDisplayList(MenuDisplayListExperienceItem, statIndicatorPos, statIndicatorMax);
        UpdateMenuScrollButtonsItem();
        break;
    }
}
