// Links the row's object: C3DAnimationSequenceData::InitialiseFromFileData(file data, pool). One bone's matrices become a track of rotations, of positions and of scalings, each of which is left out (all the same as nothing), one value, all
// values, or a palette with one byte per frame, whichever is smallest; name, frame count, sizes, factor and flags are checked against the input. The input and the result are the engine's own classes; the other units' functions are bound here.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETBYTESIZE_PASS23
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_DEBUGGER_BOUNDS_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF

#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_ADDMATRIX
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_GETTERS
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_FROMFILEDATA
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_VECTORWORD_FROMVECTOR
#define FABLE_RETAIL_C3DKEYFRAME_FROMMATRIX
#define FABLE_RETAIL_CQUATERNION_EQUALS
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#include <string.h>
#include <math.h>
#define private public
#define protected public
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMatrix3x4.h"
#include "engine/C3DVector.h"
#include "engine/C4DVector.h"
#include "engine/CQuaternion.h"
#include "engine/C3DKeyframe.h"
#include "engine/CChunkedFileChunk.h"
#include "engine/CChunkedFileSuperChunk.h"
#include "engine/C3DAnimFileSequenceChunk.h"
#include "engine/C3DAnimationSequenceData.h"
#undef private
#undef protected

#define FABLE_RETAIL_STLP_ANIMATION_BYTE_VECTOR_OWNERS
#include "stlport/fable_animation_byte_vector_owners.h"

#include <stdio.h>
#include <stdlib.h>
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=?NullChar@CCharString@@2DB")      // the test sees the class with all members public
// The input and result are real engine objects. Only external services have fixture bodies.
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) {}
CCharString::~CCharString() {}
const char CCharString::NullChar=0;
const float DELTA_NOTIONAL_ZERO=0.0001f;
CChunkedFileChunk::CChunkedFileChunk(const char*) {}
CChunkedFileChunk::~CChunkedFileChunk() {}
CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* s):CChunkedFileChunk(s) {}
CChunkedFileSuperChunk::~CChunkedFileSuperChunk() {}
C3DAnimFileSequenceChunk::C3DAnimFileSequenceChunk():CChunkedFileSuperChunk("test") {}
const CCharString CChunkedFileChunk::GetChunkDescription() const {return CCharString();}
const CCharString CChunkedFileChunk::GetChunkInfo() const {return CCharString();}
const CCharString C3DAnimFileSequenceChunk::GetChunkDescription() const {return CCharString();}
const CCharString C3DAnimFileSequenceChunk::GetChunkInfo() const {return CCharString();}
int CChunkedFileChunk::IsSuperChunk() const {return 0;}
int CChunkedFileChunk::IsUnknownType() const {return 0;}
int CChunkedFileSuperChunk::IsSuperChunk() const {return 1;}
CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk(){return 0;}
const CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() const{return 0;}
CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk(){return this;}
const CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() const{return this;}
CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk* p)const{return p;}
CChunkedFileChunk* CChunkedFileSuperChunk::InitNewInstance(CChunkedFileChunk* p)const{return p;}
CChunkedFileChunk* C3DAnimFileSequenceChunk::CreateNewInstance() const{return 0;}
void CChunkedFileSuperChunk::ReadFromFile(CDataInputStream&,unsigned long,CChunkedFileLoader&) {}
void C3DAnimFileSequenceChunk::ReadFromFile(CDataInputStream&,unsigned long,CChunkedFileLoader&) {}
void CChunkedFileSuperChunk::WriteToFile(CDataOutputStream&,CChunkedFileSaver&) const {}
void C3DAnimFileSequenceChunk::WriteToFile(CDataOutputStream&,CChunkedFileSaver&) const {}
CSimpleMemoryPool::CSimpleMemoryPool(unsigned long,unsigned long) {}
void CSimpleMemoryPool::ClearMemoryBlocks(){}
void* CSimpleMemoryPool::Allocate(unsigned long n){return malloc(n);}
bool CQuaternion::IsIdentity() const{return X==0 && Y==0 && Z==0 && W==1;}
bool CQuaternion::Equals(const CQuaternion& q) const {return X==q.X && Y==q.Y && Z==q.Z && W==q.W;}
static unsigned decoded;
bool C3DKeyframe::InitialiseFromMatrix(const CMatrix3x4& m){
    ++decoded;
    Rotation.X=m.E11; Rotation.Y=0; Rotation.Z=0; Rotation.W=1;
    Position.X=m.E41; Position.Y=m.E42; Position.Z=0; Position.W=0;
    Scaling.X=2; Scaling.Y=4; Scaling.Z=8; Scaling.W=0;
    return true;
}
static unsigned expectedMode(unsigned n,unsigned distinct,unsigned width,bool identity){
    if(distinct==1) return identity?0:1;
    return distinct<=255 && distinct*width+n<n*width?3:2;
}
static bool check(unsigned n,unsigned rq,unsigned pq,bool zeroRot,bool zeroPos,bool named){
    C3DAnimFileSequenceChunk input;
    input.BoneType=(EBoneType)3; input.SamplesPerSecond=32;
    char name[]="Spine"; CCharStringData stringData;
    stringData.Data.PData=name; stringData.Data.StringLength=5;
    input.BoneName.PStringData=named?&stringData:0;
    for(unsigned i=0;i<n;++i){
        CMatrix3x4 m; memset(&m,0,sizeof(m));
        m.E11=float(i%rq+(zeroRot?0:1));
        m.E41=zeroPos?0:float(i%pq+1); m.E42=zeroPos?0:32767.0f;
        input.Matrices.push_back(m);
    }
    CSimpleMemoryPool pool(0,0); C3DAnimationSequenceData out;
    decoded=0;
    if(!out.InitialiseFromFileData(input,pool) || decoded!=n)return false;
    unsigned r=expectedMode(n,n?rq:0,16,zeroRot),p=expectedMode(n,n?pq:0,6,zeroPos),s=n?0:2;
    unsigned rs=r==0?0:r==2?n:rq,ps=p==0?0:p==2?n:pq;
    bool ok=out.FrameCount==n && out.SamplesPerSecond==32 && out.BoneType==3
        && strcmp(out.BoneName,named?name:"")==0 && out.RotationTrackMode==r
        && out.PositionTrackMode==p && out.ScalingTrackMode==s
        && !!out.AnimatedFlag==(r>=2||p>=2||s>=2) && !!out.IdentityFlag==(r==0&&p==0&&s==0)
        && out.RotationTrackSize==rs && out.PositionTrackSize==ps
        && out.PalettedRotationTrackSize==(r==3?n:0) && out.PalettedPositionTrackSize==(p==3?n:0)
        && !!out.RotationTrack==!!rs && !!out.PositionTrack==!!ps
        && !!out.PalettedRotationTrack==(r==3) && !!out.PalettedPositionTrack==(p==3)
        && out.PositionFactor==(n&&!zeroPos?1.0f:0.0f);
    for(unsigned i=0;i<n && ok;++i){
        unsigned ri=r==3?out.PalettedRotationTrack[i]:r==1?0:i;
        unsigned pi=p==3?out.PalettedPositionTrack[i]:p==1?0:i;
        if(r==3 && ri!=i%rq || p==3 && pi!=i%pq) ok=false;
        if(rs && (ri>=rs || out.RotationTrack[ri].X!=float(i%rq+(zeroRot?0:1))
            || out.RotationTrack[ri].W!=1.0f)) ok=false;
        if(ps && (pi>=ps || out.PositionTrack[pi].X!=int(i%pq+1)
            || out.PositionTrack[pi].Y!=32767 || out.PositionTrack[pi].Z!=0)) ok=false;
    }
    free(out.BoneName); free(out.RotationTrack); free(out.PositionTrack);
    free(out.PalettedRotationTrack); free(out.PalettedPositionTrack);
    return ok;
}
int main(){
    const unsigned cases[][3]={{0,1,1},{1,1,1},{2,1,1},{2,2,2},{6,2,5},{6,5,2},
      {16,15,2},{16,2,15},{64,3,4},{64,1,2},{64,2,1},{512,255,255},{512,256,256}};
    for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
        for(unsigned r=0;r<(cases[i][1]==1?2U:1U);++r)
            for(unsigned p=0;p<(cases[i][2]==1?2U:1U);++p)
                for(unsigned name=0;name!=2;++name)
                    if(!check(cases[i][0],cases[i][1],cases[i][2],r!=0,p!=0,name!=0)) return 1;
    puts("00a4efc0_TEST PASS");return 0;
}