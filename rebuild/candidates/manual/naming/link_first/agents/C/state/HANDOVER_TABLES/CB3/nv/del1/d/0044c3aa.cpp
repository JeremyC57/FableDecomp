// CTattooDef::CTattooDef() -- the CSubDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CTattooDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C3AA, 42 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x012323B4 (RTTI .?AVCTattooDef@@ : CSubDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CTattooDef@@QAE@XZ; the constructed members are the Ego_r.pdb CTattooDef members at their retail offsets (retail = Ego_r.pdb).
// Callees: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0, CCharString::CCharString() 0x0099E4B0 (TattooName +0x28, CustomFileName +0x4C, CustomFileNameBase +0x50).
// Shape (family K090, representative 0x0044C3AA): the implicit-style default constructor: base call, vtable store, the
//   members' out-of-line default constructors in declaration order; the POD members stay uninitialised.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
#pragma optimize("s", on)   // this module is compiled for size: the deleting destructor ends in `pop ecx`

enum ECompositeBlendType { };                           // enumerators not needed here
class CTattooDef : public CSubDefClassBase {
public:
    CTattooDef();
    virtual void          Transfer(CPersistContext&);             // slot 18  0x004529AE
    virtual void          Copy(const CDefClassBase*);             // slot 19  0x00453D41
    virtual unsigned long GetSizeofClass();                       // slot 20  0x0044C3D4
    CCharString                               TattooName;                          // +0x28
    long                                      TextureLayer;                        // +0x2C
    long                                      ReplacingTextureIndex;               // +0x30
    long                                      BankIndex;                           // +0x34
    ECompositeBlendType                       Blend;                               // +0x38
    bool                                      RemovesAllTattoos;                   // +0x3C
    bool                                      Permanent;                           // +0x3D
    long                                      CoversBodyAreaFlags;                 // +0x40
    float                                     VisibilityMultiplier;                // +0x44
    long                                      SpecificCoversBodyAreaFlags;         // +0x48
    CCharString                               CustomFileName;                      // +0x4C
    CCharString                               CustomFileNameBase;                  // +0x50
    float                                     Attractiveness;                      // +0x54
    float                                     Scariness;                           // +0x58
    float                                     Goodstrength;                        // +0x5C
};

CTattooDef::CTattooDef()
{
}
