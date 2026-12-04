#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;

struct Vector { float x, y, z; };
struct Node { Node* next; Node* previous; Vector position; float weight; };
struct State { Vector position, velocity, acceleration; Node* attractors; Node* incidentals; bool cull; };
struct ForceModel { void* table; State* linked; unsigned char remaining[240]; };
struct GuardedResult { unsigned int left; Vector value; unsigned int right; };
typedef char check_state_layout[offsetof(State, incidentals) == 0x28 ? 1 : -1];

// The pure-virtual base has a native callable body. Its real derived caller passes
// the model in ECX and the hidden C3DVector result pointer on the stack (ret 4).
#ifdef _MSC_VER
extern "C" void __fastcall FixtureCallAttract(void*, void*, Vector*);
#pragma comment(linker, "/alternatename:@FixtureCallAttract@12=?DoAttractToPoint@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ")
#else
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_ATTRACTORS
#define FABLE_RETAIL_STLP_LIST
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
static void FixtureCallAttract(void* model, void*, Vector* result) {
    NCameraModes::CPhysicsForceModelBase* physical =
        reinterpret_cast<NCameraModes::CPhysicsForceModelBase*>(model);
    C3DVector v = physical->NCameraModes::CPhysicsForceModelBase::DoAttractToPoint();
    result->x = v.X;
    result->y = v.Y;
    result->z = v.Z;
}
#endif

static Vector make_vector(float x, float y, float z) {
    Vector v = {x, y, z};
    return v;
}
static void prepare(Node* nodes, int count) {
    for (int i = 0; i <= count; ++i) {
        nodes[i].previous = nodes + (i ? i - 1 : count);
        nodes[i].next = nodes + (i < count ? i + 1 : 0);
    }
}
static void add_expected(double* result, const Vector& position, const Node& node, bool incidental) {
    double x = node.position.x - position.x;
    double y = node.position.y - position.y;
    double z = node.position.z - position.z;
    double squared = x*x + y*y + z*z;
    double w = node.weight;
    if (incidental) {
        if (sqrt(squared) <= DELTA_NOTIONAL_ZERO) return;
        w *= 0.5 * exp(0.5 - 0.005 * squared);
    }
    result[0] += w*x;
    result[1] += w*y;
    result[2] += w*z;
}
static bool close_value(float observed, double expected) {
    return fabs(observed - expected) <= 0.00004 * (1.0 + fabs(expected));
}
int main() {
    for (int pass = 0; pass != 36; ++pass) {
        State state = {};
        Node permanent[4] = {}, incidental[4] = {};
        int n = pass % 4, m = (pass / 4) % 4;
        state.position = make_vector((float)(pass%3), (float)(pass%7), (float)-(pass%5));
        prepare(permanent, n);
        prepare(incidental, m);
        state.attractors = permanent;
        state.incidentals = incidental;
        ForceModel model;
        memset(&model, 0x5a, sizeof model);
        model.linked = &state;
        for (int i = 1; i <= 3; ++i) {
            permanent[i].position = make_vector(i * -3.25f, i * 1.25f, i * 4.0f);
            permanent[i].weight = i - 2.25f;
            incidental[i].position = make_vector(i * 2.5f, i * 3.0f, -i * 0.25f);
            incidental[i].weight = 2.5f - i;
        }
        if (pass % 3 == 1) incidental[1].position = state.position;
        if (pass % 3 == 2) {
            incidental[1].position = state.position;
            incidental[1].position.z += 0.00005f;
        }
        double expected[3] = {};
        for (int i = 1; i <= n; ++i) add_expected(expected, state.position, permanent[i], false);
        for (int j = 1; j <= m; ++j) add_expected(expected, state.position, incidental[j], true);
        State prior = state;
        Node old_permanent[4], old_incidental[4];
        memcpy(old_permanent, permanent, sizeof permanent);
        memcpy(old_incidental, incidental, sizeof incidental);
        GuardedResult result = {0x9bcd4321, {123, 456, 789}, 0x1234dcba};
        FixtureCallAttract(&model, 0, &result.value);
        if (result.left != 0x9bcd4321 || result.right != 0x1234dcba ||
            !close_value(result.value.x, expected[0]) || !close_value(result.value.y, expected[1]) ||
            !close_value(result.value.z, expected[2]) || memcmp(&prior, &state, sizeof state) ||
            memcmp(old_permanent, permanent, sizeof permanent) || memcmp(old_incidental, incidental, sizeof incidental))
            return 1;
    }
    puts("008fa800_TEST PASS (36 linked list and hidden-result cases)");
    return 0;
}