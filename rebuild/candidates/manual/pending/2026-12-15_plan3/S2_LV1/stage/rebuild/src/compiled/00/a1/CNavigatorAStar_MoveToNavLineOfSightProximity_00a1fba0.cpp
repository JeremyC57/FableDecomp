// CNavigatorAStar::MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool x6, float) -- forward to CalculateAndMoveToPosProximity (0x00A1E5C0) with a true first flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A1FBA0, length 70 bytes.
// Leaf: ?MoveToNavLineOfSightProximity@CNavigatorAStar@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z
// Callees: 0x00A1E5C0 (thiscall, 13 arguments; labelled CNavigatorAStar_MoveTowardGoal). Shape: no frame, each argument reloaded into eax/edx and pushed right to left, `ret 30h`.
// Name fix (PLAN3 S2_LV1): was the non-virtual stand-in ?MoveToNavLineOfSightProximity@CNavigatorAStar@@QAEXJJJJJJJJJJJJ@Z with eleven / twelve `long` slots; now the RTTI-placed virtual
//   ?MoveToNavLineOfSightProximity@CNavigatorAStar@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z (Ego_r + FableWin; CNavigatorBase slot 5), and the callee 0x00A1E5C0 is bound as its self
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
    virtual ENavigatorReturn MoveToNavLineOfSightProximity(const C3DVector& from, const C3DVector& to, float minProximity, float maxProximity, C3DVector& reached,
        bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed);
};

ENavigatorReturn CNavigatorAStar::MoveToNavLineOfSightProximity(const C3DVector& from, const C3DVector& to, float minProximity, float maxProximity, C3DVector& reached,
    bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, float speed)
{
    return CalculateAndMoveToPosProximity(from, to, minProximity, maxProximity, reached, true, b1, b2, b3, b4, b5, b6, speed);
}