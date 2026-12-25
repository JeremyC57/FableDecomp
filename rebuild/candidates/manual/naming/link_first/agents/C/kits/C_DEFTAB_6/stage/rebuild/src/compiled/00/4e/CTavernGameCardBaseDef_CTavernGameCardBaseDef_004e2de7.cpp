// CTavernGameCardBaseDef::~CTavernGameCardBaseDef() -- the compiler-generated destructor of CTavernGameCardBaseDef: CardPack (+0x78) then CardOrders (+0x6C) (reverse declaration order), then the inline CDefPointeeBase::~CDefPointeeBase() (its vptr store) and a tail jump to CResource::~CResource()
// Leaf: ??1CTavernGameCardBaseDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E2DE7, 33 bytes, thiscall, tail `jmp`.
// Identity: CTavernGameCardBaseDef -- proven; evidence: its only caller is the scalar deleting destructor 0x004E2DCB in slot 0 of vtable 0x0124258C
//   (RTTI .?AVCTavernGameCardBaseDef@@ : CSubDefClassBase, CDefClassBase, CDefPointeeBase, CResource, CIVCountedPointeeBase); FableWin.pdb names ??1CTavernGameCardBaseDef@@UAE@XZ; members per Ego_r.pdb CTavernGameCardBaseDef (CardOrders / CardPack: Ego_r.pdb +0x6C / +0x7C, retail +0x6C / +0x78 with 12-byte STLport vectors).
// Label: the manifest's "~CAIStateGroup_HoverHornetQueen" is propagated across byte-identical bodies (no CAIStateGroup_HoverHornetQueen is involved
//   except at 0x00903383).
// Callees: vector<CCardDef>::~vector @ 0x004DFA35, vector<CCardPositionsDef>::~vector @ 0x004DFA12, CResource::~CResource @ 0x009FC550 (tail jmp).
// Shape: no vptr store of CTavernGameCardBaseDef's own (the destructor is implicit: VC7.1 stores the vptr only in user-written destructors);
//   the members' destructors run in reverse order, then CDefPointeeBase's inline user-written destructor stores vtable 0x01230BA0
//   (RTTI .?AVCDefPointeeBase@@) and the call to CResource::~CResource() becomes the tail `jmp`. A size-optimised TU (odd addresses, no
//   16-byte alignment): `#pragma optimize("s", on)`. The class is destroyed once (DestroyOne) so
//   that the destructor is emitted.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
namespace std {
template <class _Tp> class allocator { public: allocator() { } };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> struct less { };
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {   // STLport: 12 bytes
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector();
    ~vector();
};
template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > >
class map {                                              // STLport: the 12-byte _Rb_tree (header proxy, node count, compare)
public:
    void*        _M_header;
    unsigned int _M_node_count;
    _Compare     _M_key_compare;
    map();
    ~map();
};
}
enum ETavernGameControlType { TAVERN_GAME_CONTROL_NONE = 0 };
class CRGBColour { public: unsigned long Colour; };
class C2DVector { public: float X, Y; };
class CCardPositionsDef;
class CCardDef;
class CTavernGameCardBaseDef : public CSubDefClassBase {
public:
    ETavernGameControlType ControlType;                  // +0x28
    float  CardWidth;                                    // +0x2c
    float  CardHeight;                                   // +0x30
    float  ImpulseScaleXbox;                             // +0x34
    float  ImpulseScalePC;                               // +0x38
    long   PointerModel;                                 // +0x3c
    float  MoveSpeed;                                    // +0x40
    float  TurnSpeed;                                    // +0x44
    float  PointerHeightOffset;                          // +0x48
    long   PointerParticleEffect;                        // +0x4c
    float  HighlightWidth;                               // +0x50
    CRGBColour HighlightColourGood;                      // +0x54
    CRGBColour HighlightColourBad;                       // +0x58
    float  CardSeparation;                               // +0x5c
    float  TableSeparation;                              // +0x60
    C2DVector PackOffset;                                // +0x64
    std::vector<CCardPositionsDef> CardOrders;           // +0x6c (~vector 0x004DFA12)
    std::vector<CCardDef> CardPack;                      // +0x78 (~vector 0x004DFA35)
};
namespace {
// Scaffolding, not retail: the qualified call makes VC7.1 write the implicit destructor. It needs no constructor, so this unit holds no class table and no constructor of the bases.
void DestroyOne(CTavernGameCardBaseDef* object) { object->CTavernGameCardBaseDef::~CTavernGameCardBaseDef(); }
}
