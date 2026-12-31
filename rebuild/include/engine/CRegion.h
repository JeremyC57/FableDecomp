#ifndef FABLE_ENGINE_CREGION_H
#define FABLE_ENGINE_CREGION_H
#ifdef FABLE_RETAIL_CREGION
// Retail opt-in (Codex pass 11 consolidation 2): the same members at the same offsets with their real types (CCharString, C2DVector) and the inline GetName (FableWin).
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
class CRegionDef;
#ifdef FABLE_RETAIL_CREGION_LOADBINARY
class CDataInputStream;
#endif
// Original names and complete native 0x58 extent; Codex pass 13 typed the members (Ego_r TPI: vector<long> Maps / VisMaps,
// CDefPointer<const CRegionDef> PDef, map<CCharString,C2DVector> MiniMapRegionExitTextOffsets), same offsets.
class CRegion {
#ifdef FABLE_RETAIL_CREGION_ADDMAP_PASS30
public:
    void AddMap(long);
#endif
protected: std::vector<long,std::allocator<long> > Maps;
protected: std::vector<long,std::allocator<long> > VisMaps;
protected: CCharString Name;
protected: CCharString DisplayName;
protected: CCharString RegionDefName;
protected: CDefPointer<CRegionDef const > PDef;
protected: CCharString MiniMapGraphic;
protected: float MiniMapScale;
protected: C2DVector MiniMapOffset;
protected: std::map<CCharString,C2DVector,std::less<CCharString>,std::allocator<std::pair<CCharString const ,C2DVector> > > MiniMapRegionExitTextOffsets;
protected: C2DVector WorldMapOffset;
protected: C2DVector NameGraphicOffset;
protected: bool AppearOnWorldMap;
protected: bool CreatureGenerationEnabled;
protected: bool SoundThemesEnabled;
#ifdef FABLE_RETAIL_CREGION_LOADBINARY
    // Retail opt-in (chunk 1013b, row 0x00507650 CWorldMap::LoadWorldFromBinaryFile): Ego_r.pdb ??0CRegion@@QAE@XZ (retail 0x006BC410),
    // ??0CRegion@@QAE@ABV0@@Z, ??1CRegion@@QAE@XZ (0x0051A110) and ?LoadBinary@CRegion@@QAEXAAVCDataInputStream@@@Z (0x006BC510), all out
    // of line in retail (the loader's inline vector<CRegion>::resize calls the constructor / destructor on its default temporary).
public:
    CRegion();
    CRegion(const CRegion& other);
    ~CRegion();
    void LoadBinary(CDataInputStream& stream);
#endif
#ifdef FABLE_RETAIL_CREGION_EXTERNAL_COPY_PASS33
// The quest inventory calls the ordinary 0051A900 copy constructor.
// The implicitly generated destructor still owns the full 0051A110 body.
public:
    CRegion();
    CRegion(const CRegion& other);
#endif
#ifdef FABLE_RETAIL_CREGION_ASSIGN
    // Nested opt-in (agent4008 scout, row 0x0060EEB0 CTCInventoryMap::ConstructPCMapList): Ego_r.pdb + FableWin.pdb
    // ??4CRegion@@QAEAAV0@ABV0@@Z, out of line in retail at 0x00519B80 (reloc_bindings.tsv binds that symbol there; the row calls it
    // six times, 0x0060FF21..0x0060FF8A, swapping regions through a default-constructed CRegion). Declaration only; use with
    // FABLE_RETAIL_CREGION_LOADBINARY (the out-of-line CRegion() 0x006BC410 / CRegion(const CRegion&) 0x0051A900 / ~CRegion 0x0051A110).
public:
    CRegion& operator=(const CRegion& other);                // 0x00519B80
#endif
#ifdef FABLE_RETAIL_CREGION_LOADFROMFILE
    // Retail opt-in (chunk H40g, row 0x00507C30 CWorldMap::LoadFromFile, which writes the protected members in place; re-based by
    // agent wfE10): Ego_r.pdb ?AddMap@CRegion@@QAEXJ@Z 0x006BC4A0, ?SetRegionDefName@CRegion@@QAEXABVCCharString@@@Z 0x006BC1D0,
    // ?SetMiniMapRegionExitTextOffsetX@CRegion@@QAEXABVCCharString@@M@Z 0x006BC4D0 / ...Y 0x006BC4F0.
    friend class CWorldMap;
public:
    void AddMap(long map);
    void SetRegionDefName(const CCharString& name);
    void SetMiniMapRegionExitTextOffsetX(const CCharString& exitName, float x);
    void SetMiniMapRegionExitTextOffsetY(const CCharString& exitName, float y);
#endif
#ifdef FABLE_RETAIL_CREGION_SAVEBINARY
    // Opt-in (agent BEH54, 2026-12-07, row 0x004FBDE0 CWorldMap::SaveWorldToBinaryFile): Ego_r.pdb 0x00557E10 / FableWin.pdb 0x01F70650
    // ?SaveBinary@CRegion@@QAEXAAVCDataOutputStream@@@Z, out of line in retail (0x006BBFD0). Declaration only.
public:
    void SaveBinary(class CDataOutputStream& stream);        // 0x006BBFD0
#endif
#ifdef FABLE_RETAIL_CREGION_TRANSFERGAMESTATE
    // Opt-in (row 0x005079C0 CWorldMap::LoadGameState, which assigns Name in place): Ego_r.pdb / FableWin.pdb
    // ?TransferGameState@CRegion@@QAEXAAVCPersistContext@@@Z, out of line in retail (0x006BC290). Declaration only.
    friend class CWorldMap;
public:
    void TransferGameState(class CPersistContext& context);  // 0x006BC290
#endif
public: const CCharString& GetName() const { return Name; }
    // Codex pass 13 (rows 0x004FD040 / 0x00501450): Ego_r / FableWin accessors; GetDisplayName, GetWorldMapOffset and
    // GetNameGraphicOffset out of line, the rest inline in retail.
    const CCharString& GetDisplayName() const;
#ifdef FABLE_RETAIL_CREGION_PREGIONDEF
    // Retail opt-in (chunk 795, row 0x0092FAB0): FableWin.pdb ?GetPRegionDef@CRegion@@QBE?AV?$CDefPointer@$$CBVCRegionDef@@@@XZ, inline in
    // retail (the caller copies PDef +0x24 in place: the null test, then the AddRef `inc dword ptr [eax+4]`, 0x00930170). Body only.
    CDefPointer<const CRegionDef> GetPRegionDef() const { return PDef; }
#endif
    const CCharString& GetRegionDefName() const { return RegionDefName; }
    bool IsOnWorldMap() const { return AppearOnWorldMap; }
    // Chunk 734 (row 0x004A5A40): FableWin.pdb / Ego_r.pdb ?IsSoundThemesEnabled@CRegion@@QBE_NXZ, inline in retail (UpdateFrame
    // reads +0x56 in place at 0x004A5C88).
    bool IsSoundThemesEnabled() const { return SoundThemesEnabled; }
    const CCharString& GetMiniMapGraphic() const { return MiniMapGraphic; }
    float GetMiniMapScale() const { return MiniMapScale; }
    const C2DVector& GetMiniMapOffset() const { return MiniMapOffset; }
    const C2DVector GetWorldMapOffset() const;
    const C2DVector GetNameGraphicOffset() const;
#ifdef FABLE_RETAIL_CREGION_WORLDMAPNAMEGRAPHIC
    // Opt-in (bwf1, CreateMapMarkers body in the 0x0060EEB0 TU): Ego_r.pdb / FableWin.pdb ?GetWorldMapNameGraphic@CRegion@@QBEKXZ, out of line.
    unsigned long GetWorldMapNameGraphic() const;                // 0x006BC380
#endif
    const std::map<CCharString,C2DVector>& GetMiniMapRegionExitTextOffsets() const { return MiniMapRegionExitTextOffsets; }
#ifdef FABLE_RETAIL_CREGION_MINIMAPREGIONEXITTEXTOFFSET
    // Opt-in (hand3c2, row 0x0064DD9A NPlayerGui::CDrawMiniMap::UpdateRegionExitNames): Ego_r.pdb
    // ?GetMiniMapRegionExitTextOffset@CRegion@@QBE_NABVCCharString@@AAVC2DVector@@@Z, out of line (0x006BC350, landed). Declaration only.
    bool GetMiniMapRegionExitTextOffset(const CCharString& exit_name, C2DVector& text_offset) const;   // 0x006BC350
#endif
    const std::vector<long>& GetMaps() const { return Maps; }
    std::vector<long>& GetVisMaps() { return VisMaps; }
};
FABLE_STATIC_ASSERT_AT(64, sizeof(CRegion)==0x58);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CRegion = 0x64.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CRegion = 0x58.
// Retail evidence: 2 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCharStringData;
class CDefPointeeBase;

#pragma pack(push, 1)
class CRegion {
public:
    unsigned char    Maps[0xc];                              // +0x00 vector<long,std::allocator<long>_>
    unsigned char    VisMaps[0xc];                           // +0x0c vector<long,std::allocator<long>_>
    CCharStringData* Name_PStringData;                       // +0x18 CCharString::PStringData
    CCharStringData* DisplayName_PStringData;                // +0x1c CCharString::PStringData
    CCharStringData* RegionDefName_PStringData;              // +0x20 CCharString::PStringData
    CDefPointeeBase* PDef_Object;                            // +0x24 CDefPointer<CRegionDef_const_>::Object
    CCharStringData* MiniMapGraphic_PStringData;             // +0x28 CCharString::PStringData
    float            MiniMapScale;                           // +0x2c
    float            MiniMapOffset_X;                        // +0x30 C2DVector::X
    float            MiniMapOffset_Y;                        // +0x34 C2DVector::Y
    unsigned char    MiniMapRegionExitTextOffsets[0xc];      // +0x38 map<CCharString,C2DVector,std::less<CCharString>,std::allocator<std::pair<CCharString_const_,C2DVector>_>_>
    float            WorldMapOffset_X;                       // +0x44 C2DVector::X
    float            WorldMapOffset_Y;                       // +0x48 C2DVector::Y
    float            NameGraphicOffset_X;                    // +0x4c C2DVector::X
    float            NameGraphicOffset_Y;                    // +0x50 C2DVector::Y
    bool             AppearOnWorldMap;                       // +0x54
    bool             CreatureGenerationEnabled;              // +0x55
    bool             SoundThemesEnabled;                     // +0x56
    unsigned char    _pad_0x57[0x1];                         // +0x57
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(103, sizeof(CRegion) == 0x58);
FABLE_STATIC_ASSERT_AT(104, offsetof(CRegion, Maps) == 0x0);
FABLE_STATIC_ASSERT_AT(105, offsetof(CRegion, VisMaps) == 0xc);
FABLE_STATIC_ASSERT_AT(106, offsetof(CRegion, Name_PStringData) == 0x18);
FABLE_STATIC_ASSERT_AT(107, offsetof(CRegion, DisplayName_PStringData) == 0x1c);
FABLE_STATIC_ASSERT_AT(108, offsetof(CRegion, RegionDefName_PStringData) == 0x20);
FABLE_STATIC_ASSERT_AT(109, offsetof(CRegion, PDef_Object) == 0x24);
FABLE_STATIC_ASSERT_AT(110, offsetof(CRegion, MiniMapGraphic_PStringData) == 0x28);
FABLE_STATIC_ASSERT_AT(111, offsetof(CRegion, MiniMapScale) == 0x2c);
FABLE_STATIC_ASSERT_AT(112, offsetof(CRegion, MiniMapOffset_X) == 0x30);
FABLE_STATIC_ASSERT_AT(113, offsetof(CRegion, MiniMapOffset_Y) == 0x34);
FABLE_STATIC_ASSERT_AT(114, offsetof(CRegion, MiniMapRegionExitTextOffsets) == 0x38);
FABLE_STATIC_ASSERT_AT(115, offsetof(CRegion, WorldMapOffset_X) == 0x44);
FABLE_STATIC_ASSERT_AT(116, offsetof(CRegion, WorldMapOffset_Y) == 0x48);
FABLE_STATIC_ASSERT_AT(117, offsetof(CRegion, NameGraphicOffset_X) == 0x4c);
FABLE_STATIC_ASSERT_AT(118, offsetof(CRegion, NameGraphicOffset_Y) == 0x50);
FABLE_STATIC_ASSERT_AT(119, offsetof(CRegion, AppearOnWorldMap) == 0x54);
FABLE_STATIC_ASSERT_AT(120, offsetof(CRegion, CreatureGenerationEnabled) == 0x55);
FABLE_STATIC_ASSERT_AT(121, offsetof(CRegion, SoundThemesEnabled) == 0x56);

#endif // FABLE_RETAIL_CREGION
#endif // FABLE_ENGINE_CREGION_H
