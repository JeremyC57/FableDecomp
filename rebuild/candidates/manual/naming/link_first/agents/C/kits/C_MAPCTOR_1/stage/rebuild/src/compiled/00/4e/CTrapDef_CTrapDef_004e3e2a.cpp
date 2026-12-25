// Leaf: ??0CTrapDef@@QAE@XZ
// CTrapDef::CTrapDef() -- base definition constructor, own vtable, the map Sound at +0x28 built out of line, TriggerHelperName at +0x40 set to -1
// Name fix (NF387, T3 nf381 0x0044C0C0): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CTrapDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; class key V in both name sets); was the made-up CDefBase.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E3E2A, length 30 bytes.
// Callees: the definition base constructor @ 0x0044C0C0, std::map<CCharString, long>::map @ 0x00430345. This class's vtable is 0x01243054 (rtti-vtables.tsv: CTrapDef).
// Shape: base, vtable, member constructor, then `or dword ptr [esi+40h],-1` -- the member at
// +0x40 is assigned -1 in the body after the member is built; the `or ..,-1` form marks the
// size-optimised def module (#pragma optimize("s", on)).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#pragma optimize("s", on)

class CSubDefClassBase { public:
    virtual void v00();
    unsigned char _body[0x24];              // +0x04..+0x28
    CSubDefClassBase();                             // 0x0044C0C0
};

class CCharString;
typedef std::map<CCharString, long > CSoundMap;
template <> std::map<CCharString, long >::map();   // 0x00430345

class CTrapDef : public CSubDefClassBase { public:                // vtable 0x01243054
    CSoundMap    Sound;                     // +0x28
    unsigned char _pad34[0xc];              // +0x34
    long         m_trapIndex;               // +0x40
    virtual void v00();
    CTrapDef();
};

CTrapDef::CTrapDef()
    : CSubDefClassBase()
    , Sound()
{
    m_trapIndex = -1;
}