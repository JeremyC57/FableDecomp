// CTCInventoryQuests::GetScreenName() const -- slot 0 of the screen's NHeroInformationScreens::CBase table: the text of the inventory definition's name, returned by value
// Leaf: ?GetScreenName@CTCInventoryQuests@@UBE?AVCWideString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0061A220, 57 bytes (+7 int3). rtti-vtables: CTCInventoryQuests vtable 0x012585A0 slot 0.
// Callee: CTCInventoryBase::GetInventoryText(long) @ 0x005BD273 (CWideString by hidden pointer); def slot 1 (+4) on release.
//
// Shape: the override of a virtual first declared in the SECONDARY base, so `this` arrives as the CBase sub-object at
// +0x130 and every primary member is a negative offset (`mov esi,[ecx-0C8h]` = PDef at +0x68, `add ecx,-130h`
// before the base call). The def pointer is copied into a LOCAL CDefPointer: the copy constructor's null-tested
// `inc [esi+4]`, the destructor's untested `dec [esi+4] ; jne ; call [edx+4]` after the call (a release on the
// object: `if (--m_refCount == 0) Destroy();`, GOTCHAS 24f/24b). The hidden result pointer (edi) is handed straight to
// GetInventoryText and returned (`mov eax,edi ; ret 4`): a by-value CWideString with a user copy constructor and
// destructor. PDef is CTCInventoryBase::PDef (PDB +0x70, retail +0x68: the two retail vectors before it are 12 bytes,
// not 16). Local model: no engine header for CTCInventoryBase / CTCInventoryQuests / CInventoryDef; the def word at +0x1EC is named
// from use. The method's real name is unknown (catalog label kept).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_VT_CTCINVENTORYQUESTS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CTCInventoryQuests.h"

CWideString CTCInventoryQuests::GetScreenName() const
{
    return GetInventoryText(GetPDef()->InventoryName);
}
#pragma optimize("s", on)      // the copies of CDefPointer<const CInventoryDef>'s functions are compiled for size, as their homes 0x00484FF9 and 0x0048548B
