// CNavigatorAStar::MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool x6, float) -- forward to CalculateAndMoveToPosProximity (0x00A1E5C0) with the 1e-4 minimum proximity (0x0129BA3C) and a false first flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A1FB00, length 80 bytes.
// Leaf: ?MoveToPos@CNavigatorAStar@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MAAV3@_N22222M@Z
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Callees: 0x00A1E5C0 (thiscall, 13 arguments; labelled CNavigatorAStar_MoveTowardGoal). Shape: no frame, each argument reloaded into eax/edx and pushed right to left, `ret 2Ch`.
// Name fix (PLAN3 S2_LV1): was the non-virtual stand-in ?MoveToPos@CNavigatorAStar@@QAEXJJJJJJJJJJJ@Z with eleven / twelve `long` slots; now the RTTI-placed virtual
//   ?MoveToPos@CNavigatorAStar@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MAAV3@_N22222M@Z (Ego_r + FableWin; CNavigatorBase slot 3), and the callee 0x00A1E5C0 is bound as its self
//   ?CalculateAndMoveToPosProximity@CNavigatorAStar@@AAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N222222M@Z (Ego_r + FableWin; was the stand-in
//   ?MoveTowardGoal@CNavigatorAStar@@QAEXJJJJJJJJJJJJJ@Z). C3DVector is only referenced (forward declaration); ENavigatorReturn is the MS forward enum.
//   The floats, references and bools are pushed as the same dwords; bytes unchanged.
class C3DVector;
enum ENavigatorReturn;                                // MS forward enum (engine/ENavigatorReturn.h)
class CNavigatorAStar { public:
private:
    ENavigatorReturn CalculateAndMoveToPosProximity(const C3DVector& from, const C3DVector& to, float minProximity, float maxProximity, C3DVector& reached,
        bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, bool b7, float speed);   // 0x00A1E5C0 (private in Ego_r / FableWin)
public:
    virtual ENavigatorReturn MoveToPos(const C3DVector& from, const C3DVector& to, float proximity, C3DVector& reached,
        bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed);
};
extern const float DELTA_NOTIONAL_ZERO;               // 0x0129BA3C: 1e-4f (copied as a dword)

ENavigatorReturn CNavigatorAStar::MoveToPos(const C3DVector& from, const C3DVector& to, float proximity, C3DVector& reached,
    bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed)
{
    return CalculateAndMoveToPosProximity(from, to, DELTA_NOTIONAL_ZERO, proximity, reached, false, b1, b2, b3, b4, b5, b6, speed);
}