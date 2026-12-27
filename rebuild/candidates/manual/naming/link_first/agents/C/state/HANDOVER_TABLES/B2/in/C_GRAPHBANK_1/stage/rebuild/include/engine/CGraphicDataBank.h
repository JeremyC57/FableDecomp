// Contract default (HP8 header health, 2026-11-29): the branch FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS + FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22 needs FABLE_RETAIL_CRESOURCELIST; its
// 11 landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone
// (gen_port probe rows 0x009FF8B0).
#if defined(FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) && defined(FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22)
#ifndef FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#endif
#endif
#ifndef FABLE_ENGINE_CGRAPHICDATABANK_H
#define FABLE_ENGINE_CGRAPHICDATABANK_H
#ifdef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFileAsync.h"
#include "engine/CResourceBank.h"
#include "engine/CArray.h"
#include "engine/CTexture.h"
#if defined(FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT) || defined(FABLE_RETAIL_CGRAPHICINFOFRAME_FREE) || defined(FABLE_RETAIL_CGRAPHICINFO_SPRITE)
#include "engine/CPixelFormat.h"
#endif
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK
#include "engine/CGraphicBankStateBlock.h"
#endif
class CGraphicInfo;class CGraphicInfoFrame;class CGraphicFrame;class CVolumeTexture;class CTextureManager;
#ifdef FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME
class CManagedTexture;
#endif
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME
class CManagedTexture;class CBankFileAsyncData;
#endif
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
class CDataInputStream;class CDataOutputStream;
#endif
class CGraphicDataBankInit; class CAFile; class CTGAToRGBAGraphicInfo; class C2DBoxI;
class CPixelFormat; class CManagedTexture; class CBankFileAsyncData;
// Both raw PDBs prove signatures and user/generated classification.
// The recorded method sequence is a reconstruction hypothesis, not proof of source order.
class CGraphicDataBank : public CBankFileAsync, public CResourceBank {
public:
    class CGraphicHeader;
    enum ETextureType {TEXTURE_TYPE_OPAQUE=0,TEXTURE_TYPE_ALPHA=1,TEXTURE_TYPE_BOOLEAN_ALPHA=2,TEXTURE_TYPE_INTERPOLATED_ALPHA=3,TEXTURE_TYPE_BUMP=4,TEXTURE_TYPE_BUMP_ALPHA=5,TEXTURE_TYPE_UNCOMPRESSED_OPAQUE=6,TEXTURE_TYPE_UNCOMPRESSED_ALPHA=7,TEXTURE_TYPE_UNCOMPRESSED_BUMP=8,TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA=9,TEXTURE_TYPE_SIGNED=10,TEXTURE_TYPE_COUNT=11};
    CGraphicDataBank();
    virtual ~CGraphicDataBank();
    void Initialise(const CGraphicDataBankInit&);
    void Uninitialise();
    const CGraphicInfo* PeekGraphic(unsigned long) const;
    const CGraphicInfoFrame* PeekGraphicInfoFrame(unsigned long, unsigned long) const;
    bool GetGraphicFrameMipmap(CGraphicFrame&, unsigned long, unsigned long, long, unsigned long) const;
    bool GetVolumeTexture(CVolumeTexture**, unsigned long, unsigned long) const;
    void FrameEnd();
    void ChangeScene();
    const CTextureManager& PeekTextureManager() const;
    CTextureManager& GetTextureManager();
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_GETPTEXTUREMANAGER_INLINE
    CCountedPointer<CTextureManager> GetPTextureManager() { return TextureManager; }   // opt-in (row 0x00B2C4E0): expanded in Fable.exe
#else
    CCountedPointer<CTextureManager> GetPTextureManager();
#endif
    void SetTextureManager(const CCountedPointer<CTextureManager>&);
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
    // Original public const scalar getters; native00b4a7xx reads268/26c.
    unsigned long GetUnloadFrameDelay() const {return UnloadFrameDelay;}
#else
    unsigned long GetUnloadFrameDelay() const;
#endif
    void SetUnloadFrameDelay(unsigned long);
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
    unsigned long GetReduceSizeFrameDelay() const {return ReduceSizeFrameDelay;}
#else
    unsigned long GetReduceSizeFrameDelay() const;
#endif
    void SetReduceSizeFrameDelay(unsigned long);
    unsigned long GetTexturePointersValidForFrames() const;
    void SetTexturePointersValidForFrames(unsigned long);
    bool GetFreezeGraphics() const;
    void SetFreezeGraphics(bool);
    virtual unsigned long GetNoFramesInGraphic(unsigned long) const;
    virtual unsigned long GetGraphicFrameWidth(unsigned long, unsigned long) const;
    virtual unsigned long GetGraphicFrameHeight(unsigned long, unsigned long) const;
    virtual unsigned long GetGraphicMaxWidth(unsigned long) const;
    virtual unsigned long GetGraphicMaxHeight(unsigned long) const;
    virtual bool IsUsingSurfaces() const;
    unsigned long Sizeof() const;
    virtual void Close();
    CPixelFormat GetPixelFormat(ETextureType) const;
    const CTexture* GetBlankTexture(ETextureType) const;
protected:
    virtual unsigned long GetDataFormatVersion();
    virtual void NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&);
    virtual void NotifyBankOpened();
    virtual void NotifyEntryUpdated(unsigned long, unsigned long, const CArray<char>&);
    virtual void NotifyEntryAdded(unsigned long, unsigned long, const CArray<char>&);
    virtual void NotifyEntryRemoved(unsigned long);
    virtual void PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&);
private:
    void CloseGraphics();
    void InitFrames();
    void InitCompression();
    static void FABLE_FASTCALL ReadGraphicHeader(CGraphicHeader&, CDataInputStream&);
    static void FABLE_FASTCALL WriteGraphicHeader(const CGraphicHeader&, CDataOutputStream&);
    static void FABLE_FASTCALL WriteMipmapLevel(unsigned long, bool, const void*, unsigned long, CDataOutputStream&, CGraphicHeader&);
    ETextureType GetTextureType(const CGraphicHeader&, bool) const;
    bool LoadGraphicFrame(CGraphicFrame&, CManagedTexture&, CBankFileAsyncData&, CGraphicInfo*, bool, unsigned long, ETextureType, bool);
    bool LoadVolumeGraphic(CManagedTexture&, CBankFileAsyncData&, const CGraphicHeader&, bool, unsigned long, bool);
    void PostTextureUpload(CTexture&);
    void UpdateAvailableMemory();
private:
    CArray<CGraphicInfo> GraphicList;
    CArray<CGraphicInfoFrame> GraphicFrameBuffer;
    bool Initialised;
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK
    CGraphicBankStateBlock StateBlock;   // opt-in (rows 0x009FEA20, 0x009FEBC0): the member as in Ego_r.pdb and FableWin.pdb; PixelFormats below too
#else
    unsigned char StateBlock[100]; // CGraphicBankStateBlock
#endif
    long TextureSizeWarningMaxWidth,TextureSizeWarningMaxHeight;
    unsigned long UnloadFrameDelay,ReduceSizeFrameDelay,TexturePointersValidForFrames;
    long MinAvailablePreloadMemory,AvailableMemory;
    bool FreezeGraphics;
    CCountedPointer<CTextureManager> TextureManager;
#if defined(FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME) || defined(FABLE_RETAIL_CGRAPHICDATABANK_STATEBLOCK)
    CPixelFormat PixelFormats[11];  // +0x288 (chunk 2004: typed, same 44 bytes; LoadGraphicFrame copies PixelFormats[type], 0x009FED57)
#else
    unsigned char PixelFormats[44]; // CPixelFormat[11]
#endif
    CTexture BlankTextures[11];
};
#else
class CGraphicDataBank : public CBankFileAsync, public CResourceBank {
public:
    class CGraphicHeader;
    enum ETextureType {TEXTURE_TYPE_OPAQUE=0,TEXTURE_TYPE_ALPHA=1,TEXTURE_TYPE_BOOLEAN_ALPHA=2,TEXTURE_TYPE_INTERPOLATED_ALPHA=3,TEXTURE_TYPE_BUMP=4,TEXTURE_TYPE_BUMP_ALPHA=5,TEXTURE_TYPE_UNCOMPRESSED_OPAQUE=6,TEXTURE_TYPE_UNCOMPRESSED_ALPHA=7,TEXTURE_TYPE_UNCOMPRESSED_BUMP=8,TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA=9,TEXTURE_TYPE_SIGNED=10,TEXTURE_TYPE_COUNT=11};
public:
    virtual ~CGraphicDataBank();
    virtual unsigned long GetNoFramesInGraphic(unsigned long) const;
    virtual unsigned long GetGraphicFrameWidth(unsigned long,unsigned long) const;
    virtual unsigned long GetGraphicFrameHeight(unsigned long,unsigned long) const;
    virtual unsigned long GetGraphicMaxWidth(unsigned long) const;
    virtual unsigned long GetGraphicMaxHeight(unsigned long) const;
    virtual bool IsUsingSurfaces() const;
    virtual void Close();
protected:
    virtual unsigned long GetDataFormatVersion();
    virtual void NotifyBankSize(unsigned long,const CArray<CBankFileDataTypeCount>&);
    virtual void NotifyBankOpened();
    virtual void NotifyEntryUpdated(unsigned long,unsigned long,const CArray<char>&);
    virtual void NotifyEntryAdded(unsigned long,unsigned long,const CArray<char>&);
    virtual void NotifyEntryRemoved(unsigned long);
    virtual void PrepareDataForInclusion(unsigned long,const CArray<CCharString>&,unsigned long,const CCountedPointer<CBankStateBlock>,CDataOutputStream&,CDataOutputStream&);
public:
#ifdef FABLE_RETAIL_CGRAPHICINFOFRAME_FREE
    unsigned long GetReduceSizeFrameDelay() const {return ReduceSizeFrameDelay;}
    unsigned long GetTexturePointersValidForFrames() const {return TexturePointersValidForFrames;}
    friend class CGraphicInfoFrame;
#endif
    const CGraphicInfo* PeekGraphic(unsigned long) const;
#ifdef FABLE_RETAIL_PRELOAD_COMPLETED_BANK_PASS29
    void FrameEnd();
#endif
    const CGraphicInfoFrame* PeekGraphicInfoFrame(unsigned long,unsigned long) const;
#ifdef FABLE_RETAIL_CENGINESKYRENDERER_MOON_PASS30
    bool GetGraphicFrameMipmap(CGraphicFrame&,unsigned long,unsigned long,long,unsigned long) const;
#endif
    const CTexture* GetBlankTexture(ETextureType) const; // native009fd150
#if defined(FABLE_RETAIL_CGRAPHICDATABANK_TEXTUREMANAGERACCESS) || defined(FABLE_RETAIL_CGRAPHICDATABANK_GETPIXELFORMAT)
    // agentC27 (row 0x009FDE80): FableWin.pdb ?GetPixelFormat@CGraphicDataBank@@QBE?AVCPixelFormat@@W4ETextureType@1@@Z (34 debug bytes)
    // and ?GetTextureManager@CGraphicDataBank@@QAEAAVCTextureManager@@XZ (25), inline in retail (0x009FDFC1..0x009FDFCD). No layout change.
    // Retail opt-in (wfE7, row 0x00B3CB30; needs FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME for the typed PixelFormats): Ego_r.pdb /
    // FableWin.pdb ?GetPixelFormat@CGraphicDataBank@@QBE?AVCPixelFormat@@W4ETextureType@1@@Z (by value; the surface-composition opt-in's body)
    // and ?GetTextureManager@CGraphicDataBank@@QAEAAVCTextureManager@@XZ, both inline in retail (the CEngineResourceManager ctor reads
    // PixelFormats[7] +0x2A4 / [6] +0x2A0 and TextureManager.Data +0x280 in place, 0x00B3DA59 / 0x00B3DBB5).
    CPixelFormat GetPixelFormat(ETextureType type) const { return PixelFormats[type]; }
    CTextureManager& GetTextureManager() { return *TextureManager; }
#endif
private:
#ifdef FABLE_RETAIL_CFRAMEDATA_UPLOADFRAME
    // Retail opt-in (wf12, row 0x009FF220): Ego_r.pdb private ?LoadVolumeGraphic@CGraphicDataBank@@AAE_NAAVCManagedTexture@@AAVCBankFileAsyncData@@ABVCGraphicHeader@1@_NK3@Z
    // (0x009FD9B0) and ?LoadGraphicFrame@CGraphicDataBank@@AAE_NAAVCGraphicFrame@@AAVCManagedTexture@@AAVCBankFileAsyncData@@PAVCGraphicInfo@@_NKW4ETextureType@1@4@Z (0x009FED30).
    bool LoadVolumeGraphic(CManagedTexture&,CBankFileAsyncData&,const CGraphicHeader&,bool,unsigned long,bool);
    bool LoadGraphicFrame(CGraphicFrame&,CManagedTexture&,CBankFileAsyncData&,CGraphicInfo*,bool,unsigned long,ETextureType,bool);
#endif
#ifdef FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
    friend class CGraphicInfo;
    ETextureType GetTextureType(const CGraphicHeader& header,bool is_bump) const;
#endif
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME
    // Retail opt-in (chunk 2004, row 0x009FED30): Ego_r.pdb / FableWin.pdb
    // ?LoadGraphicFrame@CGraphicDataBank@@AAE_NAAVCGraphicFrame@@AAVCManagedTexture@@AAVCBankFileAsyncData@@PAVCGraphicInfo@@_NKW4ETextureType@1@4@Z
    // (private; retail 0x009FED30, `ret 20h`; called by the 48-byte wrapper at 0x009FF1F0). Declaration only, no layout change.
    bool LoadGraphicFrame(CGraphicFrame& frame,CManagedTexture& managed_texture,CBankFileAsyncData& data,CGraphicInfo* info,bool,
                          unsigned long mipmap_level,ETextureType texture_type,bool);   // 0x009FED30
#endif
    CArray<CGraphicInfo> GraphicList;
    CArray<CGraphicInfoFrame> GraphicFrameBuffer;
    bool Initialised;
    unsigned char StateBlock[100]; // CGraphicBankStateBlock
    long TextureSizeWarningMaxWidth,TextureSizeWarningMaxHeight;
    unsigned long UnloadFrameDelay,ReduceSizeFrameDelay,TexturePointersValidForFrames;
    long MinAvailablePreloadMemory,AvailableMemory;
    bool FreezeGraphics;
    CCountedPointer<CTextureManager> TextureManager;
#if defined(FABLE_RETAIL_CGRAPHICDATABANK_LOADGRAPHICFRAME) || defined(FABLE_RETAIL_CGRAPHICDATABANK_GETPIXELFORMAT)
    CPixelFormat PixelFormats[11];  // +0x288 (chunk 2004: typed, same 44 bytes; LoadGraphicFrame copies PixelFormats[type], 0x009FED57)
#else
    unsigned char PixelFormats[44]; // CPixelFormat[11]
#endif
    CTexture BlankTextures[11];
};
#endif
FABLE_STATIC_ASSERT_AT(82, sizeof(CGraphicDataBank)==0x30c);
#if defined(FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT) || defined(FABLE_RETAIL_CGRAPHICINFOFRAME_FREE) || defined(FABLE_RETAIL_CGRAPHICINFO_SPRITE)
// Layout: original PDB nested class,28 bytes; native009fd700 copies7 words.
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_CGRAPHICHEADER_LOAD
class CDataInputStream;
#endif
class CGraphicDataBank::CGraphicHeader {
public:
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_CGRAPHICHEADER_LOAD
 // NF141 opt-in (q6182, row 0x009FF590 CGraphicDataBank::NotifyEntryAdded): Ego_r.pdb 0x00B568D0
 // ?Load@CGraphicHeader@CGraphicDataBank@@QAEXAAVCDataInputStream@@@Z (public; out of line in retail at 0x009FD160). No layout change.
 void Load(CDataInputStream& stream);                                   // 0x009FD160
#endif
 unsigned short Width,Height,Depth,FrameWidth,FrameHeight,FrameCount;
 CPixelFormat PixelFormat;
 unsigned char TransparencyType,MipmapLevels,IsFlatAnimatedGraphic:1;
 unsigned long FrameDataSize,CompressedMipmapSizes[1];
 CGraphicHeader():Width(0),Height(0),Depth(0),FrameWidth(0),FrameHeight(0),FrameCount(1),PixelFormat(),TransparencyType(0),MipmapLevels(0),IsFlatAnimatedGraphic(false),FrameDataSize(0) {
  for(unsigned long c_mipmap=0;c_mipmap<1;++c_mipmap) CompressedMipmapSizes[c_mipmap]=0;
 }
};
FABLE_STATIC_ASSERT_AT(95, sizeof(CGraphicDataBank::CGraphicHeader)==28);
#endif

#else
// New header (chunk 767, row 0x00B2AD80 CEngineSurfaceCompositionManager::ChangeSceneForTextureBank). Retail RTTI
// .?AVCGraphicDataBank@@ : CBankFileAsync (+0x0), CResourceBank (+0x164) (ghidra_out/rtti_bases.tsv); sizeof 0x30C (the surface
// manager's three banks sit at +0x8C / +0x398 / +0x6A4, engine/CEngineSurfaceCompositionManager.h). The bases and members are not
// modelled yet (one opaque block); only the members rows call are declared. Ego_r.pdb / FableWin.pdb ?ChangeScene@CGraphicDataBank@@QAEXXZ,
// retail 0x009FD0C0 (landed).
#include "rebuild_abi.h"
#if defined(FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION)
// Retail opt-in (chunk 2018, rows 0x00B2CB40 / 0x00B2D330 CEngineSurfaceCompositionManager): the CBankFile base at +0 (as
// FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE) plus the members the surface-composition rows reach: the default constructor
// ??0CGraphicDataBank@@QAE@XZ 0x009FEA20 and ?Initialise@CGraphicDataBank@@QAEXABVCGraphicDataBankInit@@@Z 0x009FD4E0 (Ego_r.pdb /
// FableWin.pdb; the landed Initialise row), the inline ?GetPixelFormat@CGraphicDataBank@@QBE?AVCPixelFormat@@W4ETextureType@1@@Z
// (Ego_r.pdb / FableWin.pdb; expanded at 0x00B2CF43..0x00B2CF55 as two dword copies from +0x288 / +0x28C) over PixelFormats[11]
// at +0x288 (chunk 2004's typed member, LoadGraphicFrame 0x009FED57). The rest stays opaque. Same size.
#ifndef FABLE_RETAIL_CBANKFILE_SETISSTATICMAP
#define FABLE_RETAIL_CBANKFILE_SETISSTATICMAP
#endif
#ifndef FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT
#endif
#include "engine/CBankFile.h"
#include "engine/CPixelFormat.h"
#include "engine/CArray.h"
class CGraphicDataBankInit;
class CGraphicInfo;
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION_ASYNC
// Opt-in (kit C_SETNONCACHED_1, row 0x00B2CB40): the first base typed as retail's CBankFileAsync (RTTI above, 0x164 bytes), so that the row reaches
// ?SetNonCached@CBankFileAsync@@QAEX_N@Z 0x009D5230. Same size and offsets. Needs the retail engine/CBankFileAsync.h class first.
class CGraphicDataBank : public CBankFileAsync {
#else
class CGraphicDataBank : public CBankFile {
#endif
public:
    enum ETextureType {TEXTURE_TYPE_OPAQUE=0,TEXTURE_TYPE_ALPHA=1,TEXTURE_TYPE_BOOLEAN_ALPHA=2,TEXTURE_TYPE_INTERPOLATED_ALPHA=3,TEXTURE_TYPE_BUMP=4,TEXTURE_TYPE_BUMP_ALPHA=5,TEXTURE_TYPE_UNCOMPRESSED_OPAQUE=6,TEXTURE_TYPE_UNCOMPRESSED_ALPHA=7,TEXTURE_TYPE_UNCOMPRESSED_BUMP=8,TEXTURE_TYPE_UNCOMPRESSED_BUMP_ALPHA=9,TEXTURE_TYPE_SIGNED=10,TEXTURE_TYPE_COUNT=11};
    // The nested PDB header record (28 bytes; the FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS model): TransparencyType +0x10.
    class CGraphicHeader {
    public:
        unsigned short Width,Height,Depth,FrameWidth,FrameHeight,FrameCount;  // +0x00
        CPixelFormat PixelFormat;                                             // +0x0C
        unsigned char TransparencyType,MipmapLevels,IsFlatAnimatedGraphic:1;  // +0x10
        unsigned long FrameDataSize,CompressedMipmapSizes[1];                 // +0x14
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICHEADER_SAVE
        // Opt-in (egod e07, row 0x00B2BD80 CEngineSurfaceCompositionManager::WriteTextureToBank): Ego_r.pdb ??0CGraphicHeader@CGraphicDataBank@@QAE@XZ
        // (Ego_r 0x00B57C50 = retail 0x009FD6C0, called out of line at 0x00B2BF1D) and ?Save@CGraphicHeader@CGraphicDataBank@@QBEXAAVCDataOutputStream@@@Z
        // (Ego_r 0x00B56930 = retail 0x009FD1E0). Declarations only; no layout change.
        CGraphicHeader();                                                     // 0x009FD6C0
        void Save(class CDataOutputStream& stream) const;                     // 0x009FD1E0
#endif
    };
    CGraphicDataBank();                                      // 0x009FEA20
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION_ASYNC
    virtual ~CGraphicDataBank();                             // both PDBs, declared only
protected:
    virtual unsigned long GetDataFormatVersion();            // both PDBs; the CBankFile pure virtual
public:
#endif
    void Initialise(const CGraphicDataBankInit& init);       // 0x009FD4E0
    void ChangeScene();                                      // 0x009FD0C0
    void FrameEnd();                                         // 0x009FD660 ?FrameEnd@CGraphicDataBank@@QAEXXZ (calls CResourceBank::FrameEnd 0x009FC430 on +0x164)
    CPixelFormat GetPixelFormat(ETextureType type) const { return PixelFormats[type]; }
    // ?PeekGraphic@CGraphicDataBank@@QBEPBVCGraphicInfo@@K@Z (inline in retail, 0x00B2D344..0x00B2D382: `index < size ? &GraphicList[index]
    // : 0` over the 0x2C-byte records at +0x1E0); defined in engine/CGraphicInfo.h (needs the complete CGraphicInfo).
    const CGraphicInfo* PeekGraphic(unsigned long index) const;
private:
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION_ASYNC
    unsigned char Unmodeled_0x164[0x1e0 - 0x164];            // CResourceBank +0x164 (not modelled)
#else
    unsigned char Unmodeled_0x110[0x1e0 - 0x110];            // CBankFileAsync +0x110.., CResourceBank +0x164 (not modelled)
#endif
    CArray<CGraphicInfo> GraphicList;                        // +0x1E0
    unsigned char Unmodeled_0x1ec[0x288 - 0x1ec];            // GraphicFrameBuffer .. TextureManager (not modelled)
    CPixelFormat  PixelFormats[11];                          // +0x288
    unsigned char Unmodeled_0x2b4[0x30c - 0x2b4];            // BlankTextures[11] (CTexture, not modelled)
};
// The complete CGraphicInfo record (and the inline PeekGraphic body): GraphicList's implicit destructor needs it in every TU that
// includes this branch (the constructor row 0x00B2CB40 included only this header). Include-guarded both ways.
#include "engine/CGraphicInfo.h"
#elif defined(FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE) && !defined(FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE)
// Retail opt-in (chunk 1021, row 0x00BEC680 CEngineInternalPrimitiveMeshBase::CollectStats): the RTTI base chain's CBankFile part
// (CGraphicDataBank : CBankFileAsync : CBankFile at +0, as engine/CMeshDataBank.h's FABLE_RETAIL_CMESHDATABANK_BASES models the mesh
// bank), so CBankFile's members apply to a texture bank at offset 0 (CollectStats calls ?GetEntryDataSize@CBankFile@@QBEKK@Z
// 0x009CC240 with the bank pointer unchanged, 0x00BEC76C). CBankFileAsync (0x110..0x164) and the rest stay opaque. Same size.
#include "engine/CBankFile.h"
class CGraphicDataBank : public CBankFile {
public:
    void ChangeScene();                                      // 0x009FD0C0
private:
    unsigned char Unmodeled_0x110[0x30c - 0x110];            // CBankFileAsync +0x110.., CResourceBank +0x164, own members (not modelled)
};
#else
class CGraphicDataBank {
public:
    void ChangeScene();                                      // 0x009FD0C0
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
    // Retail opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): the two graphic-size virtuals the row
    // calls through the bank's vtable, FableWin.pdb ?GetGraphicMaxWidth@CGraphicDataBank@@UBEKK@Z / ?GetGraphicMaxHeight@..@@UBEKK@Z at
    // slots 23 (+0x5C, 0x00A014D0) and 24 (+0x60, 0x00A01540) of ??_7CGraphicDataBank@@6B@ (rebuild/manifest/rtti-vtables.tsv). The
    // bases' 23 earlier slots are not modelled (placeholders keep the numbering); the vptr takes the first dword of the opaque block.
    virtual void _vslot00(); virtual void _vslot01(); virtual void _vslot02(); virtual void _vslot03(); virtual void _vslot04();
    virtual void _vslot05(); virtual void _vslot06(); virtual void _vslot07(); virtual void _vslot08(); virtual void _vslot09();
    virtual void _vslot10(); virtual void _vslot11(); virtual void _vslot12(); virtual void _vslot13(); virtual void _vslot14();
    virtual void _vslot15(); virtual void _vslot16(); virtual void _vslot17(); virtual void _vslot18(); virtual void _vslot19();
    virtual void _vslot20();
#ifdef FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
    // Retail opt-in (Codex 2026-11-09): FableWin03117420/03117450,
    // native006512b9/006512dd dispatch through21/22 with graphic and frame0.
    virtual unsigned long GetGraphicFrameWidth(unsigned long,unsigned long) const;
    virtual unsigned long GetGraphicFrameHeight(unsigned long,unsigned long) const;
#else
    virtual void _vslot21(); virtual void _vslot22();
#endif
    virtual unsigned long GetGraphicMaxWidth(unsigned long graphic) const;    // slot 23 (+0x5C) 0x00A014D0
    virtual unsigned long GetGraphicMaxHeight(unsigned long graphic) const;   // slot 24 (+0x60) 0x00A01540
private:
    unsigned char Unmodeled_0x004[0x308];                    // CBankFileAsync +0x4.., CResourceBank +0x164, own members (not modelled)
#else
private:
    unsigned char Unmodeled_0x000[0x30c];                    // CBankFileAsync +0x0, CResourceBank +0x164, own members (not modelled)
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(196, sizeof(CGraphicDataBank) == 0x30c);
#endif
#endif // FABLE_ENGINE_CGRAPHICDATABANK_H
