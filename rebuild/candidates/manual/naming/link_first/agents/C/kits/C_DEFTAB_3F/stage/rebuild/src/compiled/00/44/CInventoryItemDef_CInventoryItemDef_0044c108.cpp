// CInventoryItemDef::CInventoryItemDef() -- default constructor of a def whose only constructed member is its CEngineGraphic: the CSubDefClassBase base out of line, this class's vtable, then Graphic zeroed (bank index, animation step, render size, additive-alpha flag, type)
// Leaf: ??0CInventoryItemDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C108, 39 bytes.
// Name: Ego_r.pdb 0x004545E4, FableWin.pdb 0x01930A25. It stores the class table 0x01231DBC (RTTI name CInventoryItemDef).
// Class: engine/CInventoryItemDef.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x0044F644, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYITEMDEF_COPY_DECLS
#define FABLE_RETAIL_CINVENTORYITEMDEF_DEF_OVERRIDES
#include "engine/CInventoryItemDef.h"
#pragma optimize("s", on)

CInventoryItemDef::CInventoryItemDef()
{
}
