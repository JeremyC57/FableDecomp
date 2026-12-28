// CEngineResourceManager::SetupAlphaStippleTexture(bool rebuild) -- create the 32x32 alpha stipple texture and the four 2x2 dither textures; load the stipple threshold texture and the hardware stipple masks from the engine cache (StippleAlphaTexture.dat, version 8) or, when allowed, rebuild them and write the cache file
// Leaf: ?SetupAlphaStippleTexture@CEngineResourceManager@@AAEX_N@Z
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE + FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE (STLport resize bodies visible,
//   kept out of line) -- retail calls vector<CTexture>::resize(4) 0x0049B7F0 (0x00B3C665) and vector<unsigned long>::resize(0x2000, 0)
//   0x00464931 (0x00B3C8CA); with the plain inline bodies VC7.1 expands the second (1425v1363), with only resize(n, x) out of line it
//   expands the first (1387v1363).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3C5D0, 1363 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?SetupAlphaStippleTexture@CEngineResourceManager@@AAEX_N@Z (private, bool); retail follows the
//   PDB order BuildAlphaStippleTexture 0x00B3BE10 / BuildHWStipplePatterns 0x00B3C4B0 / SetupAlphaStippleTexture; one caller
//   (0x00B3DDB0, the resource manager's initialisation).
// Callees: malloc / free 0x00BFEA0E / 0x00BFEA14 (STLport allocator), CPixelFormat::Initialise(long,long,long,long,bool) 0x009E3790,
//   CTexture::Initialise 0x009FA280 / Lock 0x009FA450 / Unlock 0x009F9DE0 / GetSurfaceLevel 0x009F9E00, vector<CTexture>::resize(size_type)
//   0x0049B7F0, vector<unsigned long>::resize(size_type, const unsigned long&) 0x00464931, CBaseClassNonCopyable() 0x0099A2F0 / ~ 0x0099A300,
//   CWideString() 0x0099AED0 / ~ 0x0099B510, operator+(const CWideString&, const unsigned short*) 0x0099BF30, CAFile::PathExists 0x00999230,
//   CDiskFileWin32::Open 0x0099A6A0 / Close 0x0099A920, CFileDataInputStream(CAFile&, unsigned long) 0x00994700 / ~ 0x00994780,
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CSurface::CopyFromMemoryAutoSwizzle 0x009F3470 / Uninitialise 0x009F2E20,
//   CFileDataOutputStream(CAFile&) 0x00994400 / ~ 0x00994430 / Write 0x00994480, CDataOutputStream::WriteSLONG 0x00993EB0,
//   BuildAlphaStippleTexture 0x00B3BE10, BuildHWStipplePatterns 0x00B3C4B0.
// Globals: CAFile::m_errorCallback 0x013BC9FC (CAFile::DoErrorCallback: FableWin.pdb ?DoErrorCallback@CAFile@@SIXXZ, its debug COMDAT
//   0x02DD7C60 placed right after this TU's FableWin bodies), the 2x2 dither patterns 0x012A1BB0 (four 16-byte entries, read only here:
//   a function-local static table, descriptive name DitherPatterns), L"StippleAlphaTexture.dat" 0x012A1B7C.
// Same-TU callees: retail keeps the stipple array's start in esi across BuildHWStipplePatterns (0x00B3C9EA .. 0x00B3CAC3), so the TU
//   saw both Build* bodies: they are defined here (the landed bodies' logic) and kept out of line as in retail.
#include "../src/compiled/00/b3/CEngineResourceManager_BuildAlphaStippleTexture_00b3be10.cpp"
