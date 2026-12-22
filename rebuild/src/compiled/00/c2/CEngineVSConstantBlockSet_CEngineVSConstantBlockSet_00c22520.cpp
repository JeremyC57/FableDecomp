// CSoundEventSet::~CSoundEventSet() -- compiler-generated member teardown (EH-tracked) of a vertex-shader constant aggregate: the parameter blocks, data-bank arrays and resource handles in reverse declaration order
// Leaf: ??1CSoundEventSet@@QAE@XZ
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C287E0 ??1CStackOwner_00c287e0@@QAE@XZ (was ??1CResourceE@@QAE@XZ); 0x00C24240 ??1CVtable_012b3aa4@@QAE@XZ (was ??1CResourceD@@QAE@XZ); 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CParamBlock@@QAE@XZ); 0x00C23FE0 ??1CVtable_012b3a9c@@QAE@XZ (was ??1CResourceC@@QAE@XZ); 0x00C23BA0 ??1CVtable_012b3a94@@QAE@XZ (was ??1CResourceA@@QAE@XZ); 0x00C22520 ??1CSoundEventSet@@QAE@XZ (was ??1CEngineVSConstantBlockSet@@QAE@XZ)
// Flags: /EHsc
// Layout: the row label (CEngineVSConstantLayoutLights ctor) is wrong -- that class is 0x150 bytes and this is a destructor of an
// unidentified >=0x338-byte non-polymorphic aggregate (no own vptr store): 0x30-byte parameter blocks (vtables 0x012B3xxx over base
// 0x012B1AB0, a 0x28-byte CParam at +8, dtor 0x00C19250), 0x18-byte bank arrays (dtor 0x00C22A00) and resource handles
// (0x00C23BA0 / 0x00C23FE0 / 0x00C24240 / 0x00C287E0); member names are placeholders.
// Shape: retail writes no EH state before the bank arrays' destructor calls: that dtor is declared throw() (VC7.1 skips the
// state store for a no-throw member destructor); every other member updates the state.
// Binder port (NFB16 pkctr, 2026-12-08): the tree member is the shared libpk/PKCTRRedblackTree.h class (was a local
//   non-virtual model of the same name); its out-of-line destructor 0x00C19250 is called directly as ??1PKCTRRedblackTree@@UAE@XZ
//   (was ??1PKCTRRedblackTree@@QAE@XZ).
// Binder port (advisor kit r15, RULINGS 0x00C22A00 family kit): the seven 0x18-byte bank arrays are the shared libpk/PKCFrallocStatic.h
//   node pools (was a local CBankArray model); their destructor 0x00C22A00 is ??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ (was
//   ??1CBankArray@@QAE@XZ), the throw() specialisation the header declares under FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32.
// Pools (NE3, 2026-12-22): the event, playback and group pools are the shared PKCFrallocStatic<T> (were CVtable_012b3a94, _012b3a9c and _012b3aa4). The list classes stay as they were until
//   the kits of their class tables land.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"   // the seven node pools: ~PKCFrallocStatic<PKCTRRedblackNode> 0x00C22A00, declared throw()
class CSoundEvent;
struct CCodaPlayback;                          // libpk/CCodaPlayback.h
class CSoundEventGroup;
struct CVSConstantBase { virtual ~CVSConstantBase() { } long Register; };   // vtable 0x012B1AB0
struct CVSConstantMain : CVSConstantBase { virtual ~CVSConstantMain() { } PKCTRRedblackTree Param; };
struct CVSConstantAmbient : CVSConstantBase { virtual ~CVSConstantAmbient() { } PKCTRRedblackTree Param; };
struct CVSConstantDirectional : CVSConstantBase { virtual ~CVSConstantDirectional() { } PKCTRRedblackTree Param; };
struct CVSConstantPointA : CVSConstantBase { virtual ~CVSConstantPointA() { } PKCTRRedblackTree Param; };
struct CVSConstantPointB : CVSConstantBase { virtual ~CVSConstantPointB() { } PKCTRRedblackTree Param; };
struct CVSConstantPointC : CVSConstantBase { virtual ~CVSConstantPointC() { } PKCTRRedblackTree Param; };
struct CVSConstantSpot : CVSConstantBase { virtual ~CVSConstantSpot() { } PKCTRRedblackTree Param; };
struct CVSConstantShadow : CVSConstantBase { virtual ~CVSConstantShadow() { } PKCTRRedblackTree Param; };
struct CVSConstantFog : CVSConstantBase { virtual ~CVSConstantFog() { } PKCTRRedblackTree Param; };
struct CVSConstantColour : CVSConstantBase { virtual ~CVSConstantColour() { } PKCTRRedblackTree Param; };
struct CVSConstantBump : CVSConstantBase { virtual ~CVSConstantBump() { } PKCTRRedblackTree Param; };
struct CVSConstantEnv : CVSConstantBase { virtual ~CVSConstantEnv() { } PKCTRRedblackTree Param; };
struct CVSConstantSpecular : CVSConstantBase { virtual ~CVSConstantSpecular() { } PKCTRRedblackTree Param; };
struct CSoundEventSet {
    CVSConstantMain Main;
    PKCFrallocStatic<CSoundEvent> ResA;             // ~ 0x00C23BA0
    PKCFrallocStatic<PKCTRRedblackNode> Bank0;
    PKCFrallocStatic<PKCTRRedblackNode> Bank1;
    PKCFrallocStatic<PKCTRRedblackNode> Bank2;
    PKCFrallocStatic<PKCTRRedblackNode> Bank3;
    PKCFrallocStatic<PKCTRRedblackNode> Bank4;
    PKCFrallocStatic<PKCTRRedblackNode> Bank5;
    CVSConstantAmbient Ambient;
    CVSConstantDirectional Directional;
    CVSConstantPointA Point0;
    CVSConstantPointA Point1;
    CVSConstantPointA Point2;
    CVSConstantPointB PointB;
    PKCFrallocStatic<CCodaPlayback> ResC;           // ~ 0x00C23FE0
    PKCFrallocStatic<PKCTRRedblackNode> Bank6;
    CVSConstantSpot Spot;
    CVSConstantShadow Shadow;
    CVSConstantFog Fog;
    CVSConstantColour Colour;
    CVSConstantBump Bump;
    PKCFrallocStatic<CSoundEventGroup> ResD;        // ~ 0x00C24240
    long Unrecovered330;
    PKCHandleBasedMemoryPool ResE;                       // the set's pool, destructor 0x00C287E0
    ~CSoundEventSet();
};
CSoundEventSet::~CSoundEventSet()
{
}