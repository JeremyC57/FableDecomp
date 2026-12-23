// CTCInventoryStats::OnSerialise(CPersistContext&, bool) -- serialises the inventory base, then the CreaturesKilled map under the key "CreaturesKilled2"
// Leaf: ?OnSerialise@CTCInventoryStats@@UAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D7FAB, 41 bytes. rtti-vtables: CTCInventoryStats 0x01254ADC slot 1
// (catalog label "vfunc_1"; the base call it makes is CTCInventoryBase::OnSerialise, so the slot is OnSerialise).
// Callees: CTCInventoryBase::OnSerialise(CPersistContext*, bool) @ 0x005BFD5E, CPersistContext::Transfer<map<unsigned
//          long, long>>(const char*, T*) @ 0x005D8C6A (manifest "Transfer<long>"; it forwards with a zeroed default).
// Data: the literal "CreaturesKilled2" @ 0x012554C8.
//
// Shape: a size-optimised TU (`#pragma optimize("s", on)`): both arguments re-pushed straight from their slots
// (`push dword ptr [esp+0Ch]` twice, `mov esi,ecx` between them), the context re-read for the Transfer call, the member
// address formed in place with `add esi,134h` (CreaturesKilled is the first Stats member, after the 4-byte CBase vptr
// at +0x130). Local model (no engine header for CTCInventoryStats).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CPersistContext { public:
    template <class _Tp, class _Key> void TransferMap(const char* name, std::map<_Key, _Tp>& map);   // 0x005D8C6A
};
namespace NInventory {
class CTCInventoryBase { public:
    virtual void v00();
    unsigned char _pad_0x04[0x130 - 4];
protected:
    virtual void OnSerialise(CPersistContext& context, bool loading);   // 0x005BFD5E Ego_r.pdb ?OnSerialise@CTCInventoryBase@NInventory@@MAEXAAVCPersistContext@@_N@Z
};
}
namespace NHeroInformationScreens {
class CBase { public:
    virtual long vfunc_0();
};
}
class CTCInventoryStats : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase { public:
    std::map<unsigned long, long> CreaturesKilled;   // +0x134
    virtual void OnSerialise(CPersistContext& context, bool loading);   // Ego_r.pdb ?OnSerialise@CTCInventoryStats@@UAEXAAVCPersistContext@@_N@Z
};
void CTCInventoryStats::OnSerialise(CPersistContext& context, bool loading)
{
    NInventory::CTCInventoryBase::OnSerialise(context, loading);
    context.TransferMap("CreaturesKilled2", CreaturesKilled);
}