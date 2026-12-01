// 00a4cec0 C3DAnimation2::CalcLocalTransformations
// Leaf: ?CalcLocalTransformations@C3DAnimation2@@QBEXPAVC3DKeyframe@@KM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_ANIMATION_KEYFRAME_TRACKS_PASS30
#define FABLE_RETAIL_ANIMATION_KEYFRAME_FIX_POSITION_PASS30
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALBONE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCAL
#define FABLE_RETAIL_C3DANIMATION2_CONVERTTIME_BODY
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALRELATIVE
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_INTERPOLATE
#define FABLE_RETAIL_CQUATERNION_SLERP
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DKEYFRAME_SETPOSITION
#define private public
#include "engine/C3DAnimationSequence.h"
#undef private
#include "engine/C3DKeyframe.h"
#include "engine/C3DAnimation2.h"

void C3DAnimation2::CalcLocalTransformations(C3DKeyframe* dest, unsigned long dest_size, float t) const
{
    long frame;
    float fraction;
    ConvertTimeToFrames(t, frame, fraction);
    for (unsigned long c_seq = 0; c_seq < SequenceCount; ++c_seq)
        GetKeyframeInterpolateFixPos(c_seq, dest[c_seq], frame, fraction);
}

#include <math.h>
#include <stdio.h>
#include <string.h>

float GFastArcCosTable[1026];
float GFastCosTable[1025];

// Test-only construction and unused service entry points for the shared animation class.
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
C3DAnimationStats::C3DAnimationStats() {}
C3DAnimationStats::~C3DAnimationStats() {}
typedef void (C3DAnimation2::*FixBoneMethod)(unsigned long,C3DKeyframe&,unsigned long,float) const;
static unsigned fixtureCount;
static C3DAnimationSequence* fixtureSequences;
static bool* fixtureRigidMask;
static C3DVector* fixtureRigidPositions;
C3DAnimation2::C3DAnimation2() {
    Sequences = fixtureSequences;
    SequenceCount = fixtureCount;
    FrameCount = 2;
    SamplesPerSecond = 2.0f;
    RigidBoneMask = fixtureRigidMask;
    RigidBonePositions = fixtureRigidPositions;

}
C3DAnimation2::~C3DAnimation2() {}
C3DVector C3DAnimation2::GetMovementAtTime(float) const {return C3DVector(0,0,0);}
C3DVector C3DAnimation2::GetMovementOffsetAtTime(float) const {return C3DVector(0,0,0);}
bool C3DAnimation2::HasRotation() const {return false;}
CQuaternion C3DAnimation2::GetRotationAtTime(float) const {CQuaternion q; q.SetIdentity(); return q;}
void C3DAnimation2::GetDeltaMovement(CMatrix3x4&,float,float) const {}
void C3DAnimation2::RelocateData(long,void*,void*,long) {}
bool C3DAnimation2::CanRelocateData(long) const {return true;}
bool CMovableResource::CanRelocateData(long) const {return true;}
unsigned long CMovableResource::Verify() const {return 123;}

static double Component(const CQuaternion& q, unsigned k)
{
    if (k == 0) return q.X;
    if (k == 1) return q.Y;
    if (k == 2) return q.Z;
    return q.W;
}

static double Cosine(const CQuaternion& a, const CQuaternion& b)
{
    double sum = 0;
    for (unsigned k=0; k<4; ++k) sum += Component(a,k)*Component(b,k);
    return sum;
}

static double ExpectedRotation(const CQuaternion* q, const unsigned char* palette,
                              unsigned mode, unsigned frame, double portion, unsigned k)
{
    unsigned first = frame, next = 1 - frame;
    if (mode == 0) return k == 3 ? 1 : 0;
    if (mode == 1) return Component(q[0],k);
    if (mode == 3) {
        first = palette[first]; next = palette[next];
        if (first == next) return Component(q[first],k);
    }
    const double dot = Cosine(q[first],q[next]);
    const double c = fabs(dot);
    double left = 1.0-portion, right = portion;
    if (1.0-c > 0.05) {
        const double theta = acos(c);
        const double denominator = sin(theta);
        left = sin(left * theta) / denominator;
        right = sin(right * theta) / denominator;
    }
    return left*Component(q[first],k) + (dot < 0 ? -right : right)*Component(q[next],k);
}

static bool Check(unsigned rm, unsigned pm, unsigned mask, unsigned paletteCase,
                  unsigned pose, unsigned sample, unsigned bone, unsigned count, unsigned destSize)
{
    C3DAnimationSequence seq[2];
    C3DAnimationSequenceData data[2];
    CQuaternion q[2];
    C3DAnimationSequenceData::C3DVectorWord pos[2];
    unsigned char rotationIndex[2] = {1,0}, positionIndex[2] = {1,0};
    bool rigidMask[2] = {false,false};
    const C3DVector rigid[2] = {C3DVector(-17,19,23), C3DVector(29,-31,37)};
    fixtureCount=count;
    fixtureSequences = seq;
    fixtureRigidMask = mask ? rigidMask : 0;
    C3DVector rigidCopy[2] = {rigid[0],rigid[1]};
    fixtureRigidPositions = rigidCopy;
    C3DAnimation2 anim;
    rigidMask[bone] = mask == 2;
    rigidMask[1-bone] = !rigidMask[bone];
    for (unsigned n=0; n<2; ++n) {
        seq[n].Data=&data[n];
        data[n].FrameCount=2;
        data[n].RotationTrackMode=n==bone ? rm : 0;
        data[n].PositionTrackMode=n==bone ? pm : 0;
        data[n].PositionFactor=0.5f;
        data[n].RotationTrack=q; data[n].PositionTrack=pos;
        data[n].PalettedRotationTrack=rotationIndex;
        data[n].PalettedPositionTrack=positionIndex;
    }
    q[0].X=0; q[0].Y=0; q[0].Z=0; q[0].W=1;
    const float w[5]={0,0.5f,-0.5f,0.96875f,-0.96875f};
    q[1].X=0.25f; q[1].Y=-0.125f; q[1].Z=0.5f; q[1].W=w[pose];
    const short coords[2][3] = {{-16,8,24},{4,-12,28}};
    for (unsigned k=0; k<2; ++k) {
        pos[k].X=coords[k][0]; pos[k].Y=coords[k][1]; pos[k].Z=coords[k][2];
    }
    if (paletteCase & 1) rotationIndex[1]=1;
    if (paletteCase & 2) positionIndex[1]=1;
    const float times[7]={0.0f,0.125f,0.375f,0.5f,0.75f,1.375f,-0.125f};
    const float time=times[sample];
    const double scaled=time*2.0;
    const unsigned frame=(unsigned)((long)floor(scaled)) & 1;
    const float fraction=(float)(scaled-floor(scaled));
    C3DKeyframe out[4];
    memset(out,0x51,sizeof(out));
    unsigned char guard[sizeof(out)]; memcpy(guard,out,sizeof(out));
    anim.CalcLocalTransformations(&out[1],destSize,time);
    for (unsigned k=0;k<4;++k) {
        if (k==0 || k>count) {
            if (memcmp(&out[k],guard+k*sizeof(out[0]),sizeof(out[0]))) return false;
        } else if (memcmp(&out[k].Scaling,guard+k*sizeof(out[0])+32,16)) return false;
    }
    const unsigned other=1-bone;
    if (other<count) {
        const C3DKeyframe& idle=out[1+other];
        if (idle.Rotation.X!=0 || idle.Rotation.Y!=0 || idle.Rotation.Z!=0 || idle.Rotation.W!=1 || idle.Position.W!=0) return false;
        const bool fixed=mask!=0 && rigidMask[other];
        if (idle.Position.X!=(fixed?rigid[other].X:0) || idle.Position.Y!=(fixed?rigid[other].Y:0) || idle.Position.Z!=(fixed?rigid[other].Z:0)) return false;
    }
    if (bone>=count) return true;
    const C3DKeyframe& v=out[1+bone];
    if(v.Position.W!=0) return false;
    const float xyz[3]={v.Position.X,v.Position.Y,v.Position.Z};
    const float rigidXYZ[3]={rigid[bone].X,rigid[bone].Y,rigid[bone].Z};
    for (unsigned k=0;k<3;++k) {
        double want=0;
        if (mask==2) want=rigidXYZ[k];
        else if (pm==1) want=coords[0][k]*0.5;
        else if (pm>=2) {
            const unsigned a=pm==3?positionIndex[frame]:frame;
            const unsigned b=pm==3?positionIndex[1-frame]:1-frame;
            want=0.5*((1.0-fraction)*coords[a][k]+fraction*coords[b][k]);
        }
        if (xyz[k]!=want) return false;
    }
    for (unsigned k=0;k<4;++k) {
        const double want=ExpectedRotation(q,rotationIndex,rm,frame,fraction,k);
        // Tables interpolate in two stages. Compare to independently evaluated trigonometry.
        if (!(fabs(Component(v.Rotation,k)-want)<0.00005)) return false;
    }
    return true;
}

int main()
{
    const double pi=acos(-1.0);
    for(unsigned i=0;i<1026;++i) GFastArcCosTable[i]=(float)acos((double)i/512.5-1.0);
    for(unsigned i=0;i<1025;++i) GFastCosTable[i]=(float)cos((2*pi*i)/1024.0);
    unsigned cases=0;
    for(unsigned rm=0;rm<4;++rm) for(unsigned pm=0;pm<4;++pm)
    for(unsigned mask=0;mask<3;++mask) for(unsigned paletteCase=0;paletteCase<4;++paletteCase)
    for(unsigned pose=0;pose<5;++pose) for(unsigned sample=0;sample<7;++sample)
    for(unsigned bone=0;bone<2;++bone) for(unsigned count=0;count<=2;++count)
    for(unsigned destSize=0;destSize<=2;++destSize) {
        if(!Check(rm,pm,mask,paletteCase,pose,sample,bone,count,destSize)) {
            printf("case failed %u %u %u %u %u %u %u\n",rm,pm,mask,paletteCase,pose,sample,bone);
            return 1;
        }
        ++cases;
    }
    if(cases!=120960) return 2;
    puts("00a4cec0_TEST PASS");
    return 0;
}
