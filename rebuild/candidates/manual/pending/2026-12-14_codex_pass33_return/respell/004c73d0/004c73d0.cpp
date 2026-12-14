// Leaf: ?GetPos@CThing@@QBEABVC3DVector@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_POSITION_OWNER_PASS33
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThingPosition.h"

namespace {
template<class T> struct PositionAccess {
    typedef const C3DVector& (T::*Getter)() const;
    static Getter Get() {return &T::GetPos;}
};
template struct PositionAccess<CThing>;
}
