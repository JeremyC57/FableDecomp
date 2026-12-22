// CTCHeroMorph::UpdateTattoos(CVectorMap<long, CTextureLayer>& layers) -- add one composite texture layer per worn tattoo: bank tattoos use their bank texture; a valid custom tattoo reuses the cached texture while the saved file is unchanged, otherwise loads the saved picture and the base alpha picture, builds the alpha channel, registers the texture and caches its id with the file time
// Grade: RELOCATION_MATCH (header ctor landed 2026-10-31; was PENDING HEADER) (retry wave 2 sec2c): the -1 custom-tattoo test re-reads the member (`if (tattoo->BankIndex == -1)`) instead of the textureID local, so textureID lives in eax/a spill slot and tattoo keeps ebx (was 1017v1027); on engine/CDefPointer.h + fable_string.h + engine/CSubDefClassBase.h with the real GetSubDef<CTattooDef> body (0x005B1EFC, as the sibling hdr 0071d940). Compiles once the header declares CDefPointer(ENullDef); hdr/0071d3b0.verify.cpp (header text inlined + that ctor) grades RELOCATION_MATCH. The _M_insert_overflow stand-in body (invented GrowVectorStorage callee) is the landed AddCompositeTexture 0x0071DBD0 model; dropping it gives 1027v1027/51.
// Was: DIFFER(1017v1027) -- register assignment: retail keeps the tattoo def in ebx and the texture id in eax / the dead tattoo-slot word (ours: id in ebx, def in esi), so the frame packs differently; structure, callees, temporaries and the release paths as retail
// Leaf: ?UpdateTattoos@CTCHeroMorph@@QAEXAAUCTextureLayerMap@@@Z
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
#include "fable_compiler.h"
enum _D3DFORMAT { D3DFMT_UNKNOWN = 0, D3DFMT_A8R8G8B8 = 21, D3DFMT_D24S8 = 75, D3DFMT_DXT1 = 0x31545844, D3DFMT_DXT3 = 0x33545844, D3DFMT_DXT5 = 0x35545844, D3DFMT_FORCE_DWORD = 0x7fffffff };   // naming wave 25: the D3D format enum (Initialise takes it)
#include <stddef.h>
#include <new>
#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
CWideString __fastcall GetValidProfileName(const CWideString& name);   // 0x00406350
namespace NResourceDirectoryNames {
CWideString __fastcall GetTattooUserDir();               // 0x0041A650 Ego_r.pdb (was GetSaveDir_0041a650)
CWideString __fastcall GetTattooDataDir();                       // 0x0041A6A0 Ego_r.pdb (body: L"Data\\Tattoos\\"; was GetCustomTattooDir)
}
// NF176 (2026-11-20, q4312): CUserProfileManager::Get respelled in place on the row's local model to the Ego_r.pdb / FableWin.pdb static
//   __fastcall ?Get@CUserProfileManager@@SIAAV1@XZ (returns CUserProfileManager&; 107 landed rows bind it); was ?Get@CUserProfileManager@@SAPAV1@XZ (cdecl, pointer).
class CUserProfileManager { public:
    unsigned char _pad00[8];
    CWideString ProfileName;                                // +0x08
    static CUserProfileManager& __fastcall Get();           // 0x0040D2A0 ?Get@CUserProfileManager@@SIAAV1@XZ
};
class CDateAndTime { public:                                       // 28 bytes
    long Year;
    unsigned long Month, Day, Hour, Minute, Second, Millisecond;
    CDateAndTime();
    bool operator==(const CDateAndTime& other) const;       // 0x009E9AD0
};
class CWideString;
class CAFile { public:
    static CDateAndTime __fastcall GetFileModifiedTime(CWideString const&a0);   // 0x009992A0 (Ego_r.pdb ?GetFileModifiedTime@CAFile@@SI?AVCDateAndTime@@ABVCWideString@@@Z)
};

class CPixelFormat { public:
    long FormatIndex;
    void Initialise(_D3DFORMAT d3dFormat);                        // 0x009E3830
    CPixelFormat(_D3DFORMAT d3dFormat) { Initialise(d3dFormat); }
};
class C2DExtentsI;
struct CTextureFileInfo;
struct IDirect3DTexture9;
class CTexture {
public:
    IDirect3DTexture9* PD3DTexture;                         // +0x00
    unsigned long      ByteLength : 28;                     // +0x04
    unsigned long      AllocationSource : 4;
    CTexture() : PD3DTexture(0) { *(unsigned long*)((char*)this + 4) = 0; }
    ~CTexture() { Uninitialise(); }
    void Uninitialise();                                    // 0x009F9F70
    bool LoadFromBitmapFile(const CWideString& filename, const C2DExtentsI* size, const CPixelFormat* format, unsigned long mipLevels,
                            unsigned long usage, long pool, unsigned long filter, unsigned long mipFilter, CTextureFileInfo* info,
                            long unused);                   // 0x009FA340
};
class CTextureManager { public:                                    // virtual slot 36 (+0x90) registers a texture under a name
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual long AddTexture(CTexture& texture, const CCharString& name);   // slot 36
};
struct CEngineRenderer { unsigned char _pad00[0x2c]; CTextureManager* PTextures; };   // +0x2c
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public: unsigned char _pad00[0x28]; CEngineRenderer* PRenderer; };            // +0x28

#include "engine/CDefPointer.h"                             // CDefPointer(ENullDef) landed in the header 2026-10-31

enum ECompositeBlendType { COMPOSITE_BLEND_NONE = 0 };
class CTattooDef : public CSubDefClassBase {                // RTTI .?AVCTattooDef@@ : CSubDefClassBase
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CTattooDef", -1); }   // inline
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    unsigned char _pad25[0x28 - 0x25];
    CCharString         TattooName;                         // +0x28
    long                TextureLayer;                       // +0x2c
    long                ReplacingTextureIndex;              // +0x30
    long                BankIndex;                          // +0x34
    ECompositeBlendType Blend;                              // +0x38
    bool RemovesAllTattoos;                                 // +0x3c
    bool Permanent;                                         // +0x3d
    long CoversBodyAreaFlags;                               // +0x40
    float VisibilityMultiplier;                             // +0x44
    long SpecificCoversBodyAreaFlags;                       // +0x48
    CCharString         CustomFileName;                     // +0x4c
    CCharString         CustomFileNameBase;                 // +0x50
    bool IsInvalidCustomTattoo() const;                     // 0x00581765
};
class CThingBaseDef : public CDefClassBase { };
class CDefinitionManager {
    friend class CDefClassBase;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);   // 0x009ADA10
};
// The retail GetSubDef<CTattooDef> body (landed 0x005B1EFC), noinline: only UpdateTattoos is graded.
#pragma optimize("s", on)
template <>
__declspec(noinline) inline bool CDefClassBase::GetSubDef<CTattooDef>(CDefPointer<const CTattooDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CTattooDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#pragma optimize("", on)
typedef CDefPointer<const CThingBaseDef> CThingDefPointer;
class CRGBColour { public:                                         // D3DCOLOR byte order
    unsigned char B, G, R, A;
    FABLE_FORCEINLINE void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    FABLE_FORCEINLINE CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { Set(r, g, b, a); }
    FABLE_FORCEINLINE CRGBColour(const CRGBColour& other) { Set(other.R, other.G, other.B, other.A); }
};
class CCompositeBlendDesc { public:
    unsigned long       TextureIndex;                       // +0x00
    ECompositeBlendType BlendType;                          // +0x04
    CRGBColour          DiffuseColour;                      // +0x08
    CRGBColour          SpecularColour;                     // +0x0c
    FABLE_FORCEINLINE CCompositeBlendDesc(ECompositeBlendType blendType, unsigned long textureIndex, const CRGBColour& diffuse,
                                      const CRGBColour& specular)
        : TextureIndex(textureIndex), BlendType(blendType), DiffuseColour(diffuse), SpecularColour(specular) { }
    CCompositeBlendDesc(const CCompositeBlendDesc& other);   // 0x005BA48A
};
#pragma auto_inline(off)
CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc& other)
    : TextureIndex(other.TextureIndex)
    , BlendType(other.BlendType)
    , DiffuseColour(other.DiffuseColour)
    , SpecularColour(other.SpecularColour)
{
}
#pragma auto_inline(on)
struct __false_type { __false_type() { } };
struct CTextureLayer {
    long                TextureID;                          // +0x00
    CCompositeBlendDesc Blend;                              // +0x04
    CTextureLayer(long textureID, const CCompositeBlendDesc& blend) : TextureID(textureID), Blend(blend) { }
};
struct CTextureLayerPair {                                  // pair<long, CTextureLayer> (24 bytes)
    long          first;
    CTextureLayer second;
    CTextureLayerPair(const long& a, const CTextureLayer& b) : first(a), second(b) { }
};
struct CTextureLayerMap {                                   // CVectorMap<long, CTextureLayer, CKeyPairCompareLess<...> >
    CTextureLayerPair* _M_start;
    CTextureLayerPair* _M_finish;
    CTextureLayerPair* _M_end_of_storage;
    unsigned char      Compare;                             // +0x0c
    bool               Dirty;                               // +0x0d
    void _M_insert_overflow(CTextureLayerPair* pos, const CTextureLayerPair& x, const __false_type& tag,
                            unsigned long fillLength, bool atEnd);   // 0x00721060
    FABLE_FORCEINLINE void push_back(const CTextureLayerPair& x)
    {
        if (_M_finish != _M_end_of_storage) {
            if (_M_finish)
                new (_M_finish) CTextureLayerPair(x);
            ++_M_finish;
        } else
            _M_insert_overflow(_M_finish, x, __false_type(), 1UL, true);
    }
    FABLE_FORCEINLINE void Add(const long& key, const CTextureLayer& value)
    {
        push_back(CTextureLayerPair(key, value));
        Dirty = true;
    }
};
void* GrowVectorStorage(void* vector, unsigned long count);
#pragma auto_inline(off)
void CTextureLayerMap::_M_insert_overflow(CTextureLayerPair* pos, const CTextureLayerPair& x, const __false_type& tag,
                                          unsigned long fillLength, bool atEnd)
{
    CTextureLayerPair* p = (CTextureLayerPair*)GrowVectorStorage(this, fillLength);
    if (p)
        *(long*)p = x.first;
}
#pragma auto_inline(on)

struct CBankEntry {                                         // pair<long, CDateAndTime> (32 bytes)
    long         first;
    CDateAndTime second;
    CBankEntry(const long& a, const CDateAndTime& b) : first(a), second(b) { }
};
struct CBankNode {                                          // _Rb_tree_node<pair<const CCharString, pair<long, CDateAndTime> > >
    unsigned char _base[0x10];
    CCharString   Key;                                      // +0x10
    CBankEntry    Value;                                    // +0x14
};
struct CBankMap {                                           // map<CCharString, pair<long, CDateAndTime> > (12 bytes)
    CBankNode* _M_header;
    unsigned long _M_node_count;
    unsigned long _M_compare;
    CBankNode* find(const CCharString& key);                // 0x0071FAC0
    CBankNode* end() { return _M_header; }
    CBankEntry& operator[](const CCharString& key);         // 0x00721640
};
struct CThingDefVector {
    CThingDefPointer* _M_start;
    CThingDefPointer* _M_finish;
    CThingDefPointer* _M_end_of_storage;
};

class CTCHeroMorph {
public:
    void* __vftable;
    void* ParentThing;                                      // +0x04
    unsigned char _pad08[0x1c - 0x08];
    CThingDefVector Tattoos;                                // +0x1c
    CBankMap CustomToBankIndex;                             // +0x28
    private: void CreateAlphaChannel(CTexture& texture, CTexture& alpha) const; public:   // 0x0071BCD0
    void UpdateTattoos(CTextureLayerMap& layers);
};

void CTCHeroMorph::UpdateTattoos(CTextureLayerMap& layers)
{
    for (CThingDefPointer* it = Tattoos._M_start; it != Tattoos._M_finish; ++it) {
        CThingDefPointer item = *it;
        CDefPointer<const CTattooDef> tattoo(NULL_DEF);
        item->GetSubDef(&tattoo);
        if (tattoo->ReplacingTextureIndex != 0 && tattoo->BankIndex != 0) {
            long textureID = tattoo->BankIndex;
            if (tattoo->BankIndex == -1) {
                if (tattoo->IsInvalidCustomTattoo())
                    goto next;
                CUserProfileManager* profiles = &CUserProfileManager::Get();
                CWideString path = NResourceDirectoryNames::GetTattooUserDir() + GetValidProfileName(profiles->ProfileName) + L"\\"
                    + tattoo->CustomFileName.ToWideString();
                CBankNode* found = CustomToBankIndex.find(tattoo->CustomFileName);
                if (found != CustomToBankIndex.end() && found->Value.second == CAFile::GetFileModifiedTime(path)) {
                    textureID = found->Value.first;
                } else {
                    CTexture texture;
                    CPixelFormat format(D3DFMT_A8R8G8B8);
                    if (!texture.LoadFromBitmapFile(path, 0, &format, 1, 0, 2, 1, 1, 0, 0))
                        continue;
                    CTexture alpha;
                    if (!alpha.LoadFromBitmapFile(NResourceDirectoryNames::GetTattooDataDir() + tattoo->CustomFileNameBase.ToWideString(),
                                                  0, &format, 1, 0, 2, 1, 1, 0, 0))
                        continue;
                    CreateAlphaChannel(texture, alpha);
                    textureID = CMainGameComponent::Get()->PRenderer->PTextures->AddTexture(texture, tattoo->CustomFileName);
                    CustomToBankIndex[tattoo->CustomFileName] = CBankEntry(textureID, CAFile::GetFileModifiedTime(path));
                }
            }
            layers.Add(tattoo->TextureLayer,
                       CTextureLayer(tattoo->ReplacingTextureIndex,
                                     CCompositeBlendDesc(tattoo->Blend, textureID, CRGBColour(0xff, 0xff, 0xff, 0xff), CRGBColour(0, 0, 0, 0))));
        }
    next:
        ;
    }
}
// x
