// CQuickAccessItemButtonGuiDef::CQuickAccessItemButtonGuiDef(const CQuickAccessItemButtonGuiDef& other) -- copy constructor: the base definition, the class table, then every member
// Leaf: ??0CQuickAccessItemButtonGuiDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046EE2D, 57 bytes.
// Name: Ego_r.pdb 0x0047C62A and FableWin.pdb 0x01A2C1B6. Class table 0x012360A4.
// Class: engine/CQuickAccessItemButtonGuiDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF_COPY_CTOR_DECL
#include "engine/CQuickAccessItemButtonGuiDef.h"
#pragma optimize("s", on)

CQuickAccessItemButtonGuiDef::CQuickAccessItemButtonGuiDef(const CQuickAccessItemButtonGuiDef& other)
    : CParentDefClassBase(other)
    , ButtonGraphic(other.ButtonGraphic)
    , Position(other.Position)
    , Offset(other.Offset)
{
}
