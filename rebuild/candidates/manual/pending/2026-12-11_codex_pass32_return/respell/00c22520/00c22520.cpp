// Leaf: ??1CSoundEventSet@@QAE@XZ
// Flags: /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRRedblackTree.h"
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/PKCFrallocStatic.h"
class CSoundEvent;
struct CVtable_012b3a9c { unsigned char _b[0x18]; ~CVtable_012b3a9c(); };     // 0x00C23FE0
struct CVtable_012b3aa4 { unsigned char _b[0x1c]; ~CVtable_012b3aa4(); };     // 0x00C24240
struct CStackOwner_00c287e0 { unsigned char _b[0x4]; ~CStackOwner_00c287e0(); };      // 0x00C287E0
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
    PKCFrallocStatic<CSoundEvent> ResA;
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
    CVtable_012b3a9c ResC;
    PKCFrallocStatic<PKCTRRedblackNode> Bank6;
    CVSConstantSpot Spot;
    CVSConstantShadow Shadow;
    CVSConstantFog Fog;
    CVSConstantColour Colour;
    CVSConstantBump Bump;
    CVtable_012b3aa4 ResD;
    CStackOwner_00c287e0 ResE;
    ~CSoundEventSet();
};
CSoundEventSet::~CSoundEventSet()
{
}
