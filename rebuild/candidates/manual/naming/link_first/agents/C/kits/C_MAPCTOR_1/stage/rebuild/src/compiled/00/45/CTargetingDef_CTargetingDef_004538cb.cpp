// Leaf: ??0CTargetingDef@@QAE@XZ
// CTargetingDef::CTargetingDef() -- base CSubDefClassBase(), this vtable, then the map TargetingRanges at +0x74
// Name fix (NF387, T3 nf381 0x0044C0C0): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CTargetingDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; class key V in both name sets); was the made-up CBase_0044c0c0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004538CB, oracle length 26 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; lea ecx,[esi+0x74] ; mov dword ptr [esi],offset CTargetingDef::`vftable' ; call std::map<ETargetingType, float>::map ; mov eax,esi ; pop esi ; ret
// Default constructor: base CSubDefClassBase() @ 0x0044C0C0, this class's vtable (0x01232D84, named
// through rtti-vtables.tsv), then the map TargetingRanges at +0x74 (its type in Ego_r.pdb: std::map<ETargetingType, float>) is
// constructed out of line @ 0x00453429. One of 16 bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
class CSubDefClassBase { public:
    virtual void v00();
    CSubDefClassBase();                           // 0x0044C0C0
};

#include "engine/ETargetingType.h"
typedef std::map<ETargetingType, float > CTargetingRangeMap;
template <> std::map<ETargetingType, float >::map();   // 0x00453429

class CTargetingDef : public CSubDefClassBase { public:
    unsigned char _pad[0x70];
    CTargetingRangeMap TargetingRanges;                      // +0x74
    virtual void v00();
    CTargetingDef();
};

CTargetingDef::CTargetingDef()
    : CSubDefClassBase()
    , TargetingRanges()
{
}