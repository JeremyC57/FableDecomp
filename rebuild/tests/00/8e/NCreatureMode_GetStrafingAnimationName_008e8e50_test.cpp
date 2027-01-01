// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "008e8e50.cpp", which the repo tree does not have. The repo test links only the row object, so
// the test also defines C3DVector::AccurateNormalise (landed out of line at 0x00A14440) as a test model with the landed body's
// arithmetic, and prints the repo pass line. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"
namespace NCreatureMode {
CCharString FABLE_FASTCALL GetStrafingAnimationName(const C3DVector&, const C3DVector&, EMovementType);
}
#include "engine/EPlayerMode.h"
#else
#include "008e8e50.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static const CCharString* liveObjects[4];
static const char* texts[4];
static unsigned made, copied, assigned, destroyed;
static unsigned slot(const CCharString* object) {
    for (unsigned i = 0; i < 4; ++i) if (liveObjects[i] == object) return i;
    abort();
    return 0;
}
static void remember(const CCharString* object, const char* text) {
    unsigned i=slot(0);
    liveObjects[i]=object;
    texts[i]=text;
}
CCharString::CCharString(const char* text, long n) {
    if (n != -1) abort();
    remember(this,text);
    ++made;
}
CCharString::CCharString(const CCharString& other) {
    remember(this,texts[slot(&other)]);
    ++copied;
}
const CCharString& CCharString::operator=(const char* text) {
    texts[slot(this)]=text;
    ++assigned;
    return *this;
}
CCharString::~CCharString() { liveObjects[slot(this)]=0; ++destroyed; }
// Test model of the landed 0x00A14440 body (sqrt of the squared length, then multiply by its reciprocal).
C3DVector& C3DVector::AccurateNormalise()
{
    float x = X, y = Y, z = Z;
    float length = (float)sqrt(x * x + y * y + z * z);
    float inverse = 1.0f / length;
    X *= inverse; Y *= inverse; Z *= inverse;
    return *this;
}

static unsigned cases,counts[5],roundedTies;
static const char* names[] = {"STRAFE_IDLE","STRAFE_MOVEMENT_FORWARD","STRAFE_MOVEMENT_BACK","STRAFE_MOVEMENT_LEFT","STRAFE_MOVEMENT_RIGHT"};
static void exercise(C3DVector velocity, C3DVector facing, EMovementType mode) {
    double speed = sqrt(double(velocity.X)*velocity.X + double(velocity.Y)*velocity.Y + double(velocity.Z)*velocity.Z);
    double facingLength = sqrt(double(facing.X)*facing.X + double(facing.Y)*facing.Y);
    double denominator = (speed > DELTA_NOTIONAL_ZERO ? speed : 1) * (facingLength > DELTA_NOTIONAL_ZERO ? facingLength : 1);
    double longitudinal = (double(velocity.X)*facing.X + double(velocity.Y)*facing.Y)/denominator;
    double lateral = double(velocity.X)*facing.Y - double(velocity.Y)*facing.X;
    // Independent double reference avoids the exact 45-degree rounding tie.
    if (fabs(fabs(longitudinal)-sqrt(0.5)) < 1.e-6) return;
    // When nonzero products cancel, independent rounding of the two normalized vectors
    // may give either sign at a lateral tie. Exact axial zeros remain deterministic.
    if (speed > 0.005f && fabs(longitudinal)<sqrt(0.5) && lateral==0 && velocity.X*facing.Y!=0) { ++roundedTies; return; }
    int expected=0;
    if (speed > 0.005f)
        expected=fabs(longitudinal)>sqrt(0.5) ? (longitudinal<0 ? 2 : 1) : (lateral<0 ? 3 : 4);
    C3DVector oldVelocity(velocity),oldFacing(facing);
    {
        CCharString result=NCreatureMode::GetStrafingAnimationName(velocity,facing,mode);
        if (strcmp(texts[slot(&result)],names[expected]) || memcmp(&oldVelocity,&velocity,sizeof(velocity)) || memcmp(&oldFacing,&facing,sizeof(facing))) {
            fprintf(stderr,"v=(%g,%g,%g) f=(%g,%g) lateral=%.14g longitudinal=%.14g\n",velocity.X,velocity.Y,velocity.Z,facing.X,facing.Y,lateral,longitudinal);
            fprintf(stderr,"case %u expected %s got %s\n",cases,names[expected],texts[slot(&result)]);
            exit(1);
        }
    }
    ++cases;
    ++counts[expected];
}
// The overload for a CThing, 0x008E8FF0, stands in the same object. It needs these two functions; they are models here.
class CPlayer { public: EPlayerMode GetCurrentMode() const; };
class CThing { public: const CPlayer& PeekPlayer() const; };
namespace NCreatureMode { CCharString FABLE_FASTCALL GetStrafingAnimationName(const CThing&, EMovementType); }
static long player; static int playerMode, playerAsked;
EPlayerMode CPlayer::GetCurrentMode() const { if ((const void*)this != &player) abort(); ++playerAsked; return (EPlayerMode)playerMode; }
const CPlayer& CThing::PeekPlayer() const { return *(const CPlayer*)&player; }
static float facingOfThing[3];
static float* __fastcall GetFacing(void*, int, float* result) { for (int i = 0; i < 3; ++i) result[i] = facingOfThing[i]; return result; }
// The place now less the place before, the facing of slot 70, and the idle name for a player in mode 0x19.
static void exerciseThing(float dx, float dy, float dz, unsigned char type, int mode, int expected)
{
    void* table[71]; memset(table, 0, sizeof table); table[70] = (void*)&GetFacing;
    unsigned char thing[0x64]; float physics[9]; memset(thing, 0xCD, sizeof thing); memset(physics, 0xCD, sizeof physics);
    *(void***)physics = table; physics[6] = 1; physics[7] = 2; physics[8] = 4; physics[3] = 1 + dx; physics[4] = 2 + dy; physics[5] = 4 + dz;       // +0x18 before, +0x0C now
    thing[0x10] = type; *(float**)(thing + 0x60) = physics; facingOfThing[0] = 0; facingOfThing[1] = 2; facingOfThing[2] = 0; playerMode = mode; playerAsked = 0;
    CCharString result = NCreatureMode::GetStrafingAnimationName(*(const CThing*)thing, EMovementType(0));
    if (strcmp(texts[slot(&result)], names[expected]) || playerAsked != (type == 2)) { fprintf(stderr, "thing: expected %s got %s\n", names[expected], texts[slot(&result)]); exit(1); }
}
#ifdef FABLE_TEST_THING_CALLER
extern "C" void ExerciseThingCaller();
extern "C" void CheckCallerResult(const CCharString& result,unsigned id) {
    if (strcmp(texts[slot(&result)],names[id])) abort();
}
#endif
int main() {
    float values[]={0,0.00005f,0.001f,0.005f,0.006f,-3,2};
    for (unsigned i=0;i<7;++i)
        for (unsigned j=0;j<7;++j)
            for (unsigned k=0;k<7;++k)
                for (unsigned x=0;x<7;++x)
                    for (unsigned y=0;y<7;++y)
                        exercise(C3DVector(values[i],values[j],values[k]),C3DVector(values[x],values[y],values[(i+k)%7]),EMovementType((i+j+k)%6));
    if (cases<15000 || made!=cases || copied!=cases || destroyed!=2*cases || assigned!=cases-counts[0]) abort();
    for (unsigned i=0;i<5;++i) if (!counts[i]) abort();
    printf("%u strafe selections; idle=%u forward=%u back=%u left=%u right=%u; %u lateral rounding ties omitted\n",cases,counts[0],counts[1],counts[2],counts[3],counts[4],roundedTies);
#ifdef FABLE_TEST_THING_CALLER
    ExerciseThingCaller();
    puts("2048 native thing/physics dispatches through slot 70");
#endif
    exerciseThing(0, 1, 0, 1, 0x19, 1); exerciseThing(0, -1, 0, 1, 0, 2); exerciseThing(-1, 0, 0, 1, 0, 3); exerciseThing(1, 0, 0, 1, 0, 4); exerciseThing(0, 0, 0, 1, 0, 0);
    exerciseThing(0, 1, 0, 2, 0x19, 0); exerciseThing(0, 1, 0, 2, 0x18, 1); exerciseThing(0, 0, 3, 2, 3, 4);
    puts("008e8e50_TEST PASS");   // C32X port: the repo pass line
    return 0;
}