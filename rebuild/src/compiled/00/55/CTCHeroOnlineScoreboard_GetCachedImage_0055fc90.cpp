// CTCHeroOnlineScoreboard::GetCachedImage(const CWideString&, long) -- returns the logo texture for an id: from PictureCache when present, else (loading SaveDir\<folder>\<id>\logo.* into a new 256x256 A8R8G8B8 texture when the file exists) caching the result first
// Leaf: ?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z
// Flags: /GS
// Naming (NF146, 2026-11-20, q4283): 0x009F2DD0 respelled in place in the existing local CSurface from void to the PDB bool return
//   ?LoadFromBitmapFileToPreallocatedSurface@CSurface@@QAE_NABVCWideString@@K@Z (Ego_r.pdb 0x00B46AA0 + FableWin.pdb 0x030C9340; the
//   spelling the other landed callers and the self row bind); the result is unused here, so no byte changes.
// Retail: Fable.exe @ 0x0055FC90, 560 bytes, `ret 0Ch` (hidden CTexturePointer result), /GS cookie (find data).
// Ego_r.pdb `?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z`.
// Callees: map<long,CCountedPointer<CTexture> > tree find<long> 0x00566F00 (iterator by hidden pointer) / operator[] 0x005698A0,
// NResourceDirectoryNames::GetScoreboardImageCacheDir 0x0041A5B0, operator+(const CWideString&, const CWideString&) 0x0099BE70 / (const
// CWideString&, const wchar_t*) 0x0099BF30, ~CWideString 0x0099B510, GFIntToCharString 0x0099F830, CCharString::ToWideString 0x0099E480,
// ~CCharString 0x0099EAE0, CWideString::operator+= 0x0099B8D0 / 0x0099B940, CAFile::StartFileScan 0x00999760, CWideString(const
// wchar_t*) 0x0099B6B0, operator new 0x00BFEA1A, CCountedPointer<CTexture>::Reset 0x005669C0, CPixelFormat::Initialise
// 0x009E3790, CTexture::Initialise 0x009FA280, CTexture::GetSurfaceLevel 0x009F9E00, CSurface::LoadFromBitmapFileTo
// PreallocatedSurface 0x009F2DD0, CSurface::Uninitialise 0x009F2E20 (inline ~CSurface, vtable 0x0122F84C), the count
// block's destroy function, operator delete 0x00BFE9BC.
// Layout: engine/CTCHeroOnlineScoreboard.h (PictureCache +0x10, a 12-byte STLport map; node value +0x14).
// Header port (agent DEF70, 2026-12-09, run img; D-DEF64-2, T3 nf311 line 0x005698A0): every row-local model is gone. The self is both PDBs'
//   private member returning CCountedPointer<CTexture> (Ego_r.pdb 0x005D8B70 + FableWin.pdb 0x022E4320), the spelling its binder 0x0055FEC0
//   already binds. The made-up CPictureMap / CTexturePointer / SCountBlock stand-ins and their same-TU bodies are replaced by
//   std::map<long, CCountedPointer<CTexture> > (stlport/fable_map.h) and engine/CCountedPointer.h: find<long> and Reset are the header
//   bodies kept out of line (FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE, FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE: retail
//   calls 0x00566F00 / 0x005669C0 and still keeps the pointer's fields in edi / esi), operator[] is declared only
//   (FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY: retail calls 0x005698A0). The save-directory callee was a free made-up GetSaveDir: 0x0041A5B0
//   is NResourceDirectoryNames::GetScoreboardImageCacheDir. Bytes unchanged.
// Shape: the file-name buffer is wchar_t[262] (the frame is 0x23C; 260 gives 0x238; CFrontEndManager::GetProfileNames uses the same
//   size); CPixelFormat(8,8,8,8) is the inline four-long constructor (no -1 store before Initialise).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CTEXTURE_SHAREDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CTEXTURE_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CPIXELFORMAT
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CAFile.h"
#include "engine/C2DExtentsI.h"
#include "engine/ESurfacePool.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurface.h"
#include "engine/CTexture.h"
#include "engine/CTCHeroOnlineScoreboard.h"
// 0x0041A5B0: Ego_r.pdb 0x0042BE10 + FableWin.pdb 0x01913780 ?GetScoreboardImageCacheDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ, declared by
//   fable_resource_directories.h under FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR (agent DEF71, 2026-12-09, run sbdir; was a row-local declaration).
#define FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR
#include "fable_resource_directories.h"

CCountedPointer<CTexture> CTCHeroOnlineScoreboard::GetCachedImage(const CWideString& folder, long id)
{
    CCountedPointer<CTexture> texture;
    std::map<long, CCountedPointer<CTexture> >::iterator it = PictureCache.find(id);
    if (it == PictureCache.end()) {
        CWideString path = NResourceDirectoryNames::GetScoreboardImageCacheDir() + folder + L"\\";
        path += GFIntToCharString(id).ToWideString();
        path += L"\\logo.*";
        CAFile::CFileScanInfo handle;
        wchar_t file_name[262];
        if (CAFile::StartFileScan(path, handle, file_name)) {
            CWideString name(file_name);
            texture.Reset(new CTexture);
            CPixelFormat format(8, 8, 8, 8);
            texture->Initialise(C2DExtentsI(256, 256), 1, format, 0, SURFACE_POOL_MANAGED, false, false);
            texture->GetSurfaceLevel(0).LoadFromBitmapFileToPreallocatedSurface(name, 3);
        }
        PictureCache[id] = texture;
    } else {
        texture = it->second;
    }
    return texture;
}
