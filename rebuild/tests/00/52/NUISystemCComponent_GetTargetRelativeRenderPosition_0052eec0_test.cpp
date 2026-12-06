// Host model of 0x0052EEC0 NUISystem::CComponent::GetTargetRelativeRenderPosition() const: the target position (converted to screen
// units when the component uses relative positions), scaled by the position parent's (else the parent's) relative render zoom and
// offset by that parent's relative render position, unless there is no parent or the component is position-independent.
#include <stdio.h>
struct V { float X, Y; V() : X(0), Y(0) { } V(float x, float y) : X(x), Y(y) { } };
static int g_converted = 0;
static V ConvertVector(V v) { ++g_converted; return V(v.X * 2.0f, v.Y * 2.0f); }
struct Comp {
    V TargetPosition; Comp* PParent; Comp* PPositionParent; bool relative, independent; V zoom;
    Comp() : PParent(0), PPositionParent(0), relative(false), independent(false), zoom(1, 1) { }
    virtual ~Comp() { }
    virtual bool IsUsingRelativePosition() const { return relative; }
    virtual bool IsPositionIndependent() const { return independent; }
    virtual V GetTargetRelativeRenderZoom() const { return zoom; }
    virtual V GetTargetRelativeRenderPosition() const {
        V p = TargetPosition;
        if (IsUsingRelativePosition()) p = ConvertVector(p);
        Comp* parent = PPositionParent; if (!parent) parent = PParent;
        if (parent && !IsPositionIndependent()) {
            p.X *= parent->GetTargetRelativeRenderZoom().X; p.Y *= parent->GetTargetRelativeRenderZoom().Y;
            V b = parent->GetTargetRelativeRenderPosition(); p.X += b.X; p.Y += b.Y;
        }
        return p;
    }
};
int main(void) {
    int failed = 0;
    Comp root; root.TargetPosition = V(10, 20); root.zoom = V(2, 3);
    Comp child; child.TargetPosition = V(1, 1); child.PParent = &root;
    V r = child.GetTargetRelativeRenderPosition();                 // (1*2 + 10, 1*3 + 20)
    failed |= !(r.X == 12 && r.Y == 23);
    Comp other; other.TargetPosition = V(100, 100); other.zoom = V(1, 1);
    child.PPositionParent = &other;                               // the position parent wins over the parent
    r = child.GetTargetRelativeRenderPosition(); failed |= !(r.X == 101 && r.Y == 101);
    child.independent = true; r = child.GetTargetRelativeRenderPosition(); failed |= !(r.X == 1 && r.Y == 1);
    child.independent = false; child.relative = true; child.PPositionParent = 0; child.PParent = 0;
    r = child.GetTargetRelativeRenderPosition(); failed |= !(r.X == 2 && r.Y == 2 && g_converted == 1);
    printf("0052eec0_TEST %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
