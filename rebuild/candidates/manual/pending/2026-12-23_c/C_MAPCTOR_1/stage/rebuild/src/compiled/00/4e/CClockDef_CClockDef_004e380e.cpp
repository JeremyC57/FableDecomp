// Leaf: ??0CClockDef@@QAE@XZ
// CClockDef::CClockDef() -- base CSubDefClassBase(), this vtable, then the map Sound at +0x28
// Name fix (NF387, T3 nf381 0x0044C0C0): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CClockDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; class key V in both name sets); was the made-up CBase_0044c0c0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E380E, oracle length 26 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; lea ecx,[esi+0x28] ; mov dword ptr [esi],offset CClockDef::`vftable' ; call std::map<CCharString, long>::map ; mov eax,esi ; pop esi ; ret
// Default constructor: base CSubDefClassBase() @ 0x0044C0C0, this class's vtable (0x01242C34, named
// through rtti-vtables.tsv), then the map Sound at +0x28 (its type in Ego_r.pdb: std::map<CCharString, long>) is
// constructed out of line @ 0x00430345. One of 16 bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
class CSubDefClassBase { public:
    virtual void v00();
    CSubDefClassBase();                           // 0x0044C0C0
};

class CCharString;
typedef std::map<CCharString, long > CSoundMap;
template <> std::map<CCharString, long >::map();   // 0x00430345

class CClockDef : public CSubDefClassBase { public:
    unsigned char _pad[0x24];
    CSoundMap Sound;                                 // +0x28
    virtual void v00();
    CClockDef();
};

CClockDef::CClockDef()
    : CSubDefClassBase()
    , Sound()
{
}