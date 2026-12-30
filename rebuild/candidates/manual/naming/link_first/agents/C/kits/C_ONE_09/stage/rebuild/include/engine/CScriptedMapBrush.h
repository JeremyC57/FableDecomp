#ifndef FABLE_ENGINE_CSCRIPTEDMAPBRUSH_H
#define FABLE_ENGINE_CSCRIPTEDMAPBRUSH_H
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH
// Retail opt-in (header wave 2026-11-03, Codex pass 12 row 0x00821010): RTTI .?AVCScriptedMapBrush@@ : CBaseObject@0 (needs
// FABLE_RETAIL_BASE_OBJECT); the Ego_r.pdb members in order (Cells .. CreationPattern) at retail STLport sizes, containers whose
// element classes are nested and unmodelled kept opaque; sizeof 0x54 (the generated layout below). Members: the six Ego_r.pdb
// setters 0x00821010 calls out of line (?SetGameHeight@CScriptedMapBrush@@QAEXJJM@Z, ?SetTheme@..QAEXJJKK@Z,
// ?SetThemeBlend@..QAEXJJEK@Z, ?SetThingToMove@..QAEX_KABVC3DVector@@ABVC3DAngles@@@Z, ?SetThingToDelete@..QAEX_K@Z,
// ?SetThingToAdd@..QAEX_K@Z).
#include "engine/CBaseObject.h"
#include "engine/CScriptedMapBrushInit.h"
#include "engine/C3DVector.h"
#include "engine/C3DAngles.h"
class CScriptedMapBrush : public CBaseObject {
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
    // NF175 opt-in (row 0x0082E4E0 GetThingsMovement, q4390; needs _THINGSETS): Ego_r.pdb's nested CThingPosAndOrientation (24 bytes:
    // C3DVector Position +0, C3DAngles FacingAngles +0x0c), the value type of ThingsToMove.
public:
    class CThingPosAndOrientation {
    public:
        C3DVector Position;                      // +0x00
        C3DAngles FacingAngles;                  // +0x0c
    };
private:
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
    // FIX1 opt-in (rows 0x0082E3D0 GetThemeBlend / 0x0082E420 SetThemeBlend): Ego_r.pdb's nested CScriptedMapCell (20 bytes: float Height +0,
    // unsigned long Theme[3] +4, unsigned char ThemeBlend[2] +0x10) and Cells typed (STLport vector, 12 bytes: same offset; the includer
    // brings stlport/fable_containers.h).
public:
    class CScriptedMapCell {
    public:
        float Height;                            // +0x00
        unsigned long Theme[3];                  // +0x04
        unsigned char ThemeBlend[2];             // +0x10
    };
private:
    std::vector<CScriptedMapCell> Cells;         // +0x08
#else
    unsigned char Cells[12];                     // +0x08 std::vector<CScriptedMapBrush::CScriptedMapCell>
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
    // NF123 opt-in (rows 0x0082E8F0 SetThingToDelete / 0x0082E9A0 SetThingToAdd, q4518 / q4519): the two Ego_r.pdb sets typed (STLport
    // std::set<unsigned __int64>, 12 bytes each: same offsets); the includer brings stlport/fable_map.h. ThingsToMove stays opaque.
    std::set<unsigned __int64> ThingsToDelete;   // +0x14
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
    // NF175 opt-in (q4390): Ego_r.pdb's map<unsigned __int64,CThingPosAndOrientation> typed (STLport, 12 bytes: same offset).
    std::map<unsigned __int64, CThingPosAndOrientation> ThingsToMove;   // +0x20
#else
    unsigned char ThingsToMove[12];              // +0x20 std::map<unsigned __int64,CScriptedMapBrush::CThingPosAndOrientation>
#endif
    std::set<unsigned __int64> ThingsToAdd;      // +0x2c
#else
    unsigned char ThingsToDelete[12];            // +0x14 std::set<unsigned __int64>
    unsigned char ThingsToMove[12];              // +0x20 std::map<unsigned __int64,CScriptedMapBrush::CThingPosAndOrientation>
    unsigned char ThingsToAdd[12];               // +0x2c std::set<unsigned __int64>
#endif
    C2DBoxI GameArea;                            // +0x38
    CCharString BrushName;                       // +0x48
    float CreationTimeSeconds;                   // +0x4c
    long CreationPattern;                        // +0x50
public:
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
    // Opt-in (class tables, 0x01272518): the two written constructors of both PDBs, public. The copy constructor 0x00827040 is
    // compiler-generated in both PDBs and so is not declared.
    CScriptedMapBrush();                                        // 0x0082E6E0
    CScriptedMapBrush(const CScriptedMapBrushInit& init);       // 0x0082E600
#endif
    virtual ~CScriptedMapBrush();
    void SetGameHeight(long,long,float);
    void SetTheme(long,long,unsigned long,unsigned long);
    void SetThemeBlend(long,long,unsigned char,unsigned long);
    void SetThingToMove(unsigned __int64,const C3DVector&,const C3DAngles&);
    void SetThingToDelete(unsigned __int64);
    void SetThingToAdd(unsigned __int64);
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETTERS
    // Opt-in (rows 0x008203A0, 0x00820AB0, 0x00820B80): names of the PDBs, public. GetCreationTime has no address of its own in Fable.exe.
    const C2DBoxI& GetGameArea() const;                         // 0x0082E280
    float GetGameHeight(long,long) const;                       // 0x0082E290
    unsigned long GetTheme(long,long,unsigned long) const;      // 0x0082E330
    float GetCreationTime() const { return CreationTimeSeconds; }
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGLISTS
    // Opt-in (rows 0x00820790, 0x008209C0): names of the PDBs, public. Declarations only; needs stlport/fable_containers.h with FABLE_RETAIL_STLP_LIST first.
    void GetThingsToDelete(std::list<unsigned __int64>&) const;  // 0x0082E910
    void GetThingsToAdd(std::list<unsigned __int64>&) const;     // 0x0082E9C0
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
    // Opt-in (row 0x004FF900 CWorldMap::RegisterScriptedMapBrush): Ego_r.pdb ?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ, out of line in retail
    // (0x0082E250). Declaration only: no layout change.
    const CCharString& GetName() const;                         // 0x0082E250
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
    // FIX1 opt-in: Ego_r.pdb ?GetThemeBlend@CScriptedMapBrush@@QBEEJJK@Z (retail 0x0082E3D0; caller 0x008203A0 binds it).
    unsigned char GetThemeBlend(long,long,unsigned long) const;
#endif
#ifdef FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
    // NF175 opt-in (q4390): Ego_r.pdb 0x00735340 + FableWin.pdb 0x027CABD0 ?GetThingsMovement@CScriptedMapBrush@@QBEABVCThingPosAndOrientation@1@_K@Z.
    const CThingPosAndOrientation& GetThingsMovement(unsigned __int64) const;
#endif
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CScriptedMapBrush)==0x54);
#else // FABLE_RETAIL_CSCRIPTEDMAPBRUSH
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CScriptedMapBrush = 0x64.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CScriptedMapBrush = 0x54.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCharStringData;

#pragma pack(push, 1)
class CScriptedMapBrush {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    Cells[0xc];                             // +0x08 vector<CScriptedMapBrush::CScriptedMapCell,std::allocator<CScriptedMapBrush::CScriptedMapCell>_>
    unsigned char    ThingsToDelete[0xc];                    // +0x14 set<unsigned___int64,std::less<unsigned___int64>,std::allocator<unsigned___int64>_>
    unsigned char    ThingsToMove[0xc];                      // +0x20 map<unsigned___int64,CScriptedMapBrush::CThingPosAndOrientation,std::less<unsigned___int64>,std::allocator<std::pair<unsigned___int64_const_,CScriptedMapBrush::CThingPosAndOrientation>_>_>
    unsigned char    ThingsToAdd[0xc];                       // +0x2c set<unsigned___int64,std::less<unsigned___int64>,std::allocator<unsigned___int64>_>
    long             GameArea_TLX;                           // +0x38 C2DBoxI::TLX
    long             GameArea_TLY;                           // +0x3c C2DBoxI::TLY
    long             GameArea_BRX;                           // +0x40 C2DBoxI::BRX
    long             GameArea_BRY;                           // +0x44 C2DBoxI::BRY
    CCharStringData* BrushName_PStringData;                  // +0x48 CCharString::PStringData
    float            CreationTimeSeconds;                    // +0x4c
    long             CreationPattern;                        // +0x50
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(64, sizeof(CScriptedMapBrush) == 0x54);
FABLE_STATIC_ASSERT_AT(65, offsetof(CScriptedMapBrush, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(66, offsetof(CScriptedMapBrush, Cells) == 0x8);
FABLE_STATIC_ASSERT_AT(67, offsetof(CScriptedMapBrush, ThingsToDelete) == 0x14);
FABLE_STATIC_ASSERT_AT(68, offsetof(CScriptedMapBrush, ThingsToMove) == 0x20);
FABLE_STATIC_ASSERT_AT(69, offsetof(CScriptedMapBrush, ThingsToAdd) == 0x2c);
FABLE_STATIC_ASSERT_AT(70, offsetof(CScriptedMapBrush, GameArea_TLX) == 0x38);
FABLE_STATIC_ASSERT_AT(71, offsetof(CScriptedMapBrush, GameArea_TLY) == 0x3c);
FABLE_STATIC_ASSERT_AT(72, offsetof(CScriptedMapBrush, GameArea_BRX) == 0x40);
FABLE_STATIC_ASSERT_AT(73, offsetof(CScriptedMapBrush, GameArea_BRY) == 0x44);
FABLE_STATIC_ASSERT_AT(74, offsetof(CScriptedMapBrush, BrushName_PStringData) == 0x48);
FABLE_STATIC_ASSERT_AT(75, offsetof(CScriptedMapBrush, CreationTimeSeconds) == 0x4c);
FABLE_STATIC_ASSERT_AT(76, offsetof(CScriptedMapBrush, CreationPattern) == 0x50);

#endif // FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#endif // FABLE_ENGINE_CSCRIPTEDMAPBRUSH_H
