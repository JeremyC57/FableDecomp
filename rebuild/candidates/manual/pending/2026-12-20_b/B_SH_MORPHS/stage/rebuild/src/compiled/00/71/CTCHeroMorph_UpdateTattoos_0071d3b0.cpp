// CTCHeroMorph::UpdateTattoos(CVectorMap<long, CTextureLayer>& layers) -- add one composite texture layer per worn tattoo: bank tattoos use their bank texture; a valid custom tattoo reuses the cached texture while the saved file is unchanged, otherwise loads the saved picture and the base alpha picture, builds the alpha channel, registers the texture and caches its id with the file time
// Leaf: ?UpdateTattoos@CTCHeroMorph@@ABEXAAV?$CVectorMap@JVCTextureLayer@CTCHeroMorph@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@@@Z
// Grade: RELOCATION_MATCH (header ctor landed 2026-10-31; was PENDING HEADER) (retry wave 2 sec2c): the -1 custom-tattoo test re-reads the member (`if (tattoo->BankIndex == -1)`) instead of the textureID local, so textureID lives in eax/a spill slot and tattoo keeps ebx (was 1017v1027); on engine/CDefPointer.h + fable_string.h + engine/CSubDefClassBase.h with the real GetSubDef<CTattooDef> body (0x005B1EFC, as the sibling hdr 0071d940). Compiles once the header declares CDefPointer(ENullDef); hdr/0071d3b0.verify.cpp (header text inlined + that ctor) grades RELOCATION_MATCH. The _M_insert_overflow stand-in body (invented GrowVectorStorage callee) is the landed AddCompositeTexture 0x0071DBD0 model; dropping it gives 1027v1027/51.
// Was: DIFFER(1017v1027) -- register assignment: retail keeps the tattoo def in ebx and the texture id in eax / the dead tattoo-slot word (ours: id in ebx, def in esi), so the frame packs differently; structure, callees, temporaries and the release paths as retail
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Naming wave 18: the global stand-in g_pEngine (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071D3B0, 1027 bytes, `ret 4`, aligned (and esp,-8) frame.
// Callees: GetSubDef<const CTattooDef> 0x005B1EFC, CTattooDef::IsInvalidCustomTattoo 0x00581765, CUserProfileManager::Get
//   0x0040D2A0, GetValidProfileName 0x00406350, save / custom-tattoo directories 0x0041A650 / 0x0041A6A0, operator+ 0x0099BE70 /
//   0x0099BF30, CCharString::ToWideString 0x0099E480, map find 0x0071FAC0 / operator[] 0x00721640, GetFileModifiedTime 0x009992A0,
//   CDateAndTime::operator== 0x009E9AD0, CPixelFormat::Initialise 0x009E3830, CTexture::LoadFromBitmapFile 0x009FA340 /
//   Uninitialise 0x009F9F70, CTCHeroMorph::CreateAlphaChannel 0x0071BCD0, CCompositeBlendDesc copy 0x005BA48A,
//   _M_insert_overflow 0x00721060 (landed AddCompositeTexture 0x0071DBD0 model).
// Layout: CTCHeroMorph Tattoos +0x1c, CustomToBankIndex +0x28 (landed AddTattoo 0x0071DA70); CTattooDef (engine/CTattooDef.h)
//   TextureLayer +0x2c, ReplacingTextureIndex +0x30, BankIndex +0x34, Blend +0x38, CustomFileName +0x4c, CustomFileNameBase +0x50.
// B_SH_TATTOO (2026-12-22): the body of GetSubDef<CTattooDef> below is inline and size-mode, so this copy is pick-any and equals the home 0x005B1EFC.
// B_SH_MORPHS (2026-12-22): this row is now an Option S thin row of 0x0071DE80 (CTCHeroMorph::UpdateTextureMorphs), whose file holds the body; the notes above describe the former row-local text.
// CTCHeroMorph::UpdateTattoos
// Option S thin row: an ordinary function of the translation unit of CTCHeroMorph::UpdateTextureMorphs 0x0071DE80; that unit holds the body and this row has no code of its own.
#include "../src/compiled/00/71/CTCHeroMorph_UpdateTextureMorphs_0071de80.cpp"
