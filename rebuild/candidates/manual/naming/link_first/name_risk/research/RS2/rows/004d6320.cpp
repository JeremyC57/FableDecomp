// CTCVolumeContainmentTrackerDef::CTCVolumeContainmentTrackerDef() -- base CSubDefClassBase() then this class's vtable
// Name fix (NF381): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CTCVolumeContainmentTrackerDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; was CShoveHaPennyRegionDef, whose own ctor is 0x007D10F0 in tc_tavern_game_shove_ha_penny.obj).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D6320, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; mov dword ptr [esi],offset CTCVolumeContainmentTrackerDef::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0044C0C0 runs, then the compiler stores this class's vtable (0x0123E0C4
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
class CDefClassBase; class CPersistContext;
class CSubDefClassBase : public CDefClassBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).

 public:
    CSubDefClassBase();                           // 0x0044C0C0
};

class CTCVolumeContainmentTrackerDef : public CSubDefClassBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Copy(const CDefClassBase *);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext &);
 public:
    CTCVolumeContainmentTrackerDef();
};

CTCVolumeContainmentTrackerDef::CTCVolumeContainmentTrackerDef()
    : CSubDefClassBase()
{
}