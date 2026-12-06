// NCreatureMode::CModeSitFloor::CModeSitFloor(CThing*, const CCharString&) -- CModeSitBase(thing), own vtable, the CAnimFilterOfGroup member built from the group name
// Leaf: ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x008D7CA0 ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z (was ??0CModeSitBase@@QAE@PAVCThing@@@Z); the model class is wrapped in namespace NCreatureMode (PDB scope) with a using-declaration
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AC3C0, length 36 bytes (+ int3 padding).
// Callees: NCreatureMode::CModeSitBase::CModeSitBase(CThing*) @ 0x008D7CA0, CAnimFilterOfGroup::
// CAnimFilterOfGroup(const CCharString&) @ 0x0073E8F0 (out of line here; the manifest calls it
// "CConsole::SendMessageToUser", a propagated name). Vtable 0x01267BBC = NCreatureMode::CModeSitFloor
// (rtti-vtables.tsv); the manifest's "CConsoleCommandBase" label is propagated.
// Layout = Ego_r.pdb: CModeSitBase is 0x2c bytes (IdleCounter +0x1c, PlayingIdle +0x20, PRemoveAction
// +0x24), CModeSitFloor adds the Filter member at +0x2c (size 0x38). Two stack arguments (`ret 8`):
// Respell (agent BEH2 namefix2 run, NAME_FIXES 2026-12-06): was the global ??0CModeSitFloor@@QAE@PAVCThing@@ABVCCharString@@@Z; now the class is in
//   namespace NCreatureMode with a CThing& owner, the Ego_r.pdb (0x008EA0E0) + FableWin.pdb (0x02A93D80) spelling
//   ??0CModeSitFloor@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@@Z, which the landed binders 0x008A8C60 / 0x009392A0 already bind. Rename inside the
//   row-local model only (R522-7): no member, vfptr or layout change; the vftable becomes ??_7CModeSitFloor@NCreatureMode@@6B@ (RTTI's spelling).
// the owning creature for the base and the animation-group name for the filter.
class CThing;

class CCharString { public: void* PStringData; };

class CAnimFilterOfGroup { public:
    virtual void v00();                                         // vtable 0x01267568
    CCharString   Group;                                        // +4
    unsigned long GroupCRC;                                     // +8
    CAnimFilterOfGroup(const CCharString& name);                // 0x0073E8F0
};

namespace NCreatureMode { struct CModeSitBase {
    virtual void v00();
    unsigned char _body[0x28];                                  // +0x04..+0x2b
    CModeSitBase(CThing& thing);                                // 0x008D7CA0
}; } using NCreatureMode::CModeSitBase;

namespace NCreatureMode {
struct CModeSitFloor : CModeSitBase {
    CAnimFilterOfGroup Filter;                                  // +0x2c
    virtual void v00();                                         // own vtable 0x01267BBC
    CModeSitFloor(CThing& thing, const CCharString& group);
};

CModeSitFloor::CModeSitFloor(CThing& thing, const CCharString& group)
    : CModeSitBase(thing)
    , Filter(group)
{
}}
