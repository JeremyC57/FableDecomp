// CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString& group1, const CCharString& group2, const CCharString& group3) -- copy the three group names and cache their CRCs
// Leaf: ??0CAnimFilterOf3Groups@@QAE@ABVCCharString@@00@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073E0D0, 178 bytes (+14 int3), __fastcall `ret 0Ch`.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (x3), Calc @ 0x004014A0 (x3, the CRC-32 kernel; the
//   shared empty literal 0x0129AAF4 stands in for a name with no data block). Vtable 0x01267480 = CAnimFilterOf3Groups
//   (rtti-vtables.tsv: slot 0 0x0073E1D0, slot 1 Clone 0x0073E2F0, slot 2 the deleting dtor 0x0073E190).
// Caller: the landed CAnimFilterOf3Groups::Clone 0x0073E2F0 (and the creature-mode constructors).
// Label: the manifest's "CAnimFilterOf3Groups_Init" is descriptive; Ego_r.pdb names the constructor
//   `??0CAnimFilterOf3Groups@@QAE@ABVCCharString@@00@Z`. Layout = Ego_r.pdb CAnimFilterOf3Groups (28 bytes): Group1..3
//   +4/+8/+0xC, Group1CRC..Group3CRC +0x10/+0x14/+0x18.
// Shape: the vtable store, the three copy-constructed names (init list), then each CRC from the PARAMETER (`edi`, `ebx`,
//   `ebp`), never the member: `GroupNCRC = Calc(0, groupN.GetPString(), groupN.GetLength());`; the CAnimFilterBase
//   constructor is inline and its vtable store is dead.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CCRC.h"
#include "engine/CAnimFilterOf3Groups.h"

namespace {
void DestroyOne(CAnimFilterOf3Groups* filter) { filter->CAnimFilterOf3Groups::~CAnimFilterOf3Groups(); }   // Fidelity: scaffolding, not retail; unused: with a second user of the destructor the compiler expands it in the deleting destructor 0x0073E190
}

CAnimFilterOf3Groups::CAnimFilterOf3Groups(const CCharString& group1, const CCharString& group2, const CCharString& group3)
    : Group1(group1)
    , Group2(group2)
    , Group3(group3)
{
    Group1CRC = CCRC::Calc(0, group1.GetAsCharArray(), group1.GetLength());
    Group2CRC = CCRC::Calc(0, group2.GetAsCharArray(), group2.GetLength());
    Group3CRC = CCRC::Calc(0, group3.GetAsCharArray(), group3.GetLength());
}
