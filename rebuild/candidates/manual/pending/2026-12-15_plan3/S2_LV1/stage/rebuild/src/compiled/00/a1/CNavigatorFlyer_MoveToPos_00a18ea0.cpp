// CNavigatorFlyer::MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool x6, float) -- forward to this navigator's virtual MoveToPosProximity (slot 4) with the 1e-4 minimum proximity (0x0129BA3C) inserted after the second
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A18EA0, length 80 bytes.
// Leaf: ?MoveToPos@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MAAV3@_N22222M@Z
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Shape: no frame, every argument reloaded into edx and pushed right to left, the vtable fetched mid-way, `ret 2Ch`.
// Name fix (PLAN3 S2_LV1): was the non-virtual stand-in ?MoveToPos@CNavigatorFlyer@@QAEXJJJJJJJJJJJ@Z with eleven `long` slots; now the
//   RTTI-placed virtual ?MoveToPos@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MAAV3@_N22222M@Z (Ego_r + FableWin; CNavigatorBase
//   slot 3). Slot 4 is CNavigatorBase::MoveToPosProximity (engine/CNavigatorBase.h). C3DVector is only referenced; ENavigatorReturn is the MS
//   forward enum. Bytes unchanged.
class C3DVector;
enum ENavigatorReturn;                                // MS forward enum (engine/ENavigatorReturn.h)
extern const float DELTA_NOTIONAL_ZERO;               // 0x0129BA3C: 1e-4f (copied as a dword)
class CNavigatorFlyer { public:
    virtual void v000(); virtual void v001(); virtual void v002();
    virtual ENavigatorReturn MoveToPos(const C3DVector& from, const C3DVector& to, float proximity, C3DVector& reached,
        bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed);                                       // slot 3
    virtual ENavigatorReturn MoveToPosProximity(const C3DVector& from, const C3DVector& to, float minProximity, float maxProximity,
        C3DVector& reached, bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed);                    // slot 4 (+0x10)
};

ENavigatorReturn CNavigatorFlyer::MoveToPos(const C3DVector& from, const C3DVector& to, float proximity, C3DVector& reached,
    bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed)
{
    return MoveToPosProximity(from, to, DELTA_NOTIONAL_ZERO, proximity, reached, b1, b2, b3, b4, b5, b6, speed);
}
