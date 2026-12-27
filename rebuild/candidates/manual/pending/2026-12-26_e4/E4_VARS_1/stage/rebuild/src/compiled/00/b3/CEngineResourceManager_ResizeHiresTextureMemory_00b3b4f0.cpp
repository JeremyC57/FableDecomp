// CEngineResourceManager::ResizeHiresTextureMemory(long sizeKB) -- flushes the graphic bank and the surface-composition cache, then resizes the main bank's texture pool to as many 512x512 DXT1 textures as fit in the given kilobytes (bank level forced to 0 meanwhile); returns the pool's result
// Leaf: ?ResizeHiresTextureMemory@CEngineResourceManager@@QAE_NJ@Z
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Naming (NF172, 2026-11-20, q5130): the surface-composition callee 0x00B2AD80 respelled in place to Ego_r.pdb 0x009CBC20 / FableWin.pdb
//   0x02D8BF20 ?ChangeSceneForTextureBank@CEngineSurfaceCompositionManager@@QAEXXZ (the self row's Leaf; body CompletedBankFile.ChangeScene()
//   at +0x398, which is why the main bank's scene change comes first here); was the stand-in FlushCache.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3B4F0, length 136 bytes.
// Signature from Ego_r.pdb: ?ResizeHiresTextureMemory@CEngineResourceManager@@QAE_NJ@Z.
// Callees: 0x009FD0C0 CGraphicDataBank::ChangeScene() (bank at +0x954), 0x00B2AD80 the surface-composition manager's
// flush (global @ 0x01436EAC; the manifest's _Cons_val label is propagated), 0x009E3830 CPixelFormat::Initialise(
// D3DFORMAT) with D3DFMT_DXT1 ('DXT1' = 0x31545844), 0x00A698F0 CalculateTextureSize(unsigned long, unsigned long,
// bool, const CPixelFormat&) (`__fastcall`), 0x009FD100 the main bank's level setter (the landed FrameEnd 0x00B3B870
// calls it with 3; the manifest label is propagated), 0x00A6ABE0 the texture manager's pool resize by format
// (bank +0x280: texture size, texture count) -> bool.
// Layout: the retail resource manager keeps its two graphic banks at +0x954 / +0x958 (the PDB's GraphicBanks[1] /
// MainGraphicBank sit at +0xa88 / +0xa8c in engine/CEngineResourceManager.h, whose mesh-bank members are wider than
// retail's), so `this` is modelled locally with the retail offsets; the bank's level word is at +0x26c and its
// texture manager at +0x280.
// Shape: the pixel format is the single `push ecx` frame word; the main bank's level is read into a local (ebp)
// before the level is forced to 0; the count is a signed division of the byte size by the texture size; the
// bool result rides in bl across the final setter call.

enum _D3DFORMAT { D3DFMT_DXT1 = 0x31545844 };
typedef _D3DFORMAT D3DFORMAT;
class CPixelFormat {
public:
    long m_format;
    void Initialise(D3DFORMAT format);                   // 0x009E3830
};
class CTextureManager {
public:
    static unsigned long __fastcall CalculateTextureSize(unsigned long a0, unsigned long a1, bool a2, CPixelFormat const&a3);   // 0x00A698F0 (Ego_r.pdb ?CalculateTextureSize@CTextureManager@@SIKKK_NABVCPixelFormat@@@Z)
private:
public:
    bool ResizePoolTextureCount(unsigned long textureSize, unsigned long textureCount);   // 0x00A6ABE0 (NF306: Ego_r + FableWin QAE_NKK; was ResizePoolByFormat(long, long))
};
class CGraphicDataBank {
public:
    unsigned char    _pad00[0x26c];
    long             m_level;                            // +0x26c
    unsigned char    _pad270[0x10];
    CTextureManager* m_pTextureManager;                  // +0x280
    void ChangeScene();                                  // 0x009FD0C0
    void SetReduceSizeFrameDelay(unsigned long delay);   // 0x009FD100 (Ego_r / FableWin ?SetReduceSizeFrameDelay@CGraphicDataBank@@QAEXK@Z)
};
class CEngineSurfaceCompositionManager {
public:
    void ChangeSceneForTextureBank();                    // 0x00B2AD80
};
namespace NEngineInternal { extern CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }   // 0x01436EAC (Ego_r.pdb, FableWin.pdb)

class CEngineResourceManager {
public:
    unsigned char     _pad00[0x954];
    CGraphicDataBank* m_pGraphicBank;                    // +0x954
    CGraphicDataBank* m_pMainGraphicBank;                // +0x958
    bool ResizeHiresTextureMemory(long sizeKB);
};

bool CEngineResourceManager::ResizeHiresTextureMemory(long sizeKB)
{
    m_pGraphicBank->ChangeScene();
    NEngineInternal::GPSurfaceCompositionManager->ChangeSceneForTextureBank();
    CPixelFormat format;
    format.Initialise(D3DFMT_DXT1);
    long textureSize = CTextureManager::CalculateTextureSize(0x200, 0x200, true, format);
    long level = m_pMainGraphicBank->m_level;
    m_pMainGraphicBank->SetReduceSizeFrameDelay(0);
    bool result = m_pMainGraphicBank->m_pTextureManager->ResizePoolTextureCount(textureSize, (sizeKB << 10) / textureSize);
    m_pMainGraphicBank->SetReduceSizeFrameDelay(level);
    return result;
}