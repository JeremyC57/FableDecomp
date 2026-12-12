// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT). The repo test links only the row object, and the
// row calls CMemoryDataOutputStream::GetLength 0x00994B40 and PeekData 0x00995E70, which Codex's linked run took from the landed
// objects, so the test defines test models of both (Data finish - start; Data start) beside Codex's other fixture members.
// Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
struct ConstraintTest;
#define private private: friend struct ConstraintTest; private
#define protected protected: friend struct ConstraintTest; protected
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLESIMULATION
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_PARTICLE_EXECUTE_PASS32
#include "engine/CParticleProgram.h"
#include "engine/TConstraintType.h"
#undef protected
#undef private
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00ae1a90.cpp"
#endif

CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CCharString::CCharString(){ memset(this,0,sizeof(*this)); }
CCharString::~CCharString(){}
CDataStream::~CDataStream(){}
CDataOutputStream::~CDataOutputStream(){}
CMemoryDataOutputStream::CMemoryDataOutputStream():CurrentPosition(0){}
CMemoryDataOutputStream::~CMemoryDataOutputStream(){}
void CMemoryDataOutputStream::Write(const void*,long){assert(false);}
void CMemoryDataOutputStream::Close(){}
void CMemoryDataOutputStream::SetPosition(unsigned long p){CurrentPosition=p;}
unsigned long CMemoryDataOutputStream::GetPosition() const{return CurrentPosition;}
unsigned long CMemoryDataOutputStream::GetLength() const{return (unsigned long)Data.size();}   // test model of 0x00994B40 (finish - start)
const void* CMemoryDataOutputStream::PeekData() const{return Data.begin();}   // test model of 0x00995E70 (Data.GetAsCArray())
CParticleProgram::CParticleProgram(){}
CParticleProgram::~CParticleProgram(){}
void CParticleProgram::RelocateData(long,void*,void*,long){}
CParticleSimulation::CParticleSimulation():MaximumAdjustment(0){}
CParticleSimulation::~CParticleSimulation(){}
void CParticleSimulation::RelocateData(long,void*,void*,long){}
bool CMovableResource::CanRelocateData(long) const{return true;}
unsigned long CMovableResource::Verify() const{return 123;}

static unsigned long records[128], expected[128], counts[128];
static unsigned used,events,observed;
static const char* base;
static unsigned append(unsigned long type,unsigned long count,unsigned words){
    unsigned start=used;
    records[used++]=type;
    records[used++]=count;
    records[used++]=words*sizeof(unsigned long);
    for(unsigned i=0;i<words;++i) records[used++]=0xf0000000+i;
    return (start+3)*sizeof(unsigned long);
}
void CParticleSimulation::SatisfyDistanceConstraints(const CParticleDistanceConstraint* p,unsigned long count){
    assert(observed<events);
    assert((const char*)p==base+expected[observed]);
    assert(count==counts[observed]);
    ++observed;
    MaximumAdjustment=1.0f;
}
struct ConstraintTest {
    static void run(CParticleProgram& program,CParticleSimulation& sim,unsigned iterations,float tolerance,bool pending){
        CArray<char>& array=program.Constraints.Data;
        if(!array._M_start){
            array._M_start=(char*)malloc(sizeof(records));
            assert(array._M_start);
            array._M_end_of_storage._M_data=array._M_start+sizeof(records);
        }
        base=array._M_start;
        memcpy(array._M_start,records,used*sizeof(unsigned long));
        array._M_finish=array._M_start+used*sizeof(unsigned long);
        observed=0;
#ifdef TEST_INTEGRATED
        program.ApplyConstraints(sim,iterations,tolerance);
#else
        program.ExecuteProgram(sim);
#endif
        assert(observed==events);
        assert(program.LoopStack.size()==(pending?1u:0u));
        if(pending) {
            assert(program.LoopStack.back().LoopCount==4);
            assert(program.LoopStack.back().Position==used*sizeof(unsigned long));
        }
    }
};
int main(){
    CParticleProgram program;
    CParticleSimulation sim;
    unsigned cases=0;
    for(unsigned a=0;a<4;++a) for(unsigned b=0;b<4;++b) for(unsigned variant=0;variant<16;++variant){
        used=0;events=0;
        if(variant&1)append(CONSTRAINT_END_REPEAT,0,0);
        append(CONSTRAINT_REPEAT,a,variant&1);
        unsigned long p=append(CONSTRAINT_DISTANCE,variant,1);
        append(CONSTRAINT_REPEAT,b,(variant>>1)&1);
        unsigned long q=append(CONSTRAINT_DISTANCE,42,2);
        append(CONSTRAINT_END_REPEAT,0,0);
        append(CONSTRAINT_END_REPEAT,0,0);
        for(unsigned ignored=3;ignored<9;++ignored) append(ignored,100,ignored%3);
        if(variant&4)append(CONSTRAINT_REPEAT,4,0);
        unsigned iterations=1+(variant&3);
        float tolerance=(variant&8)?1.0f:0.0f;
#ifdef TEST_INTEGRATED
        unsigned passes=tolerance>=1?1:iterations;
#else
        unsigned passes=1;
#endif
        for(unsigned pass=0;pass<passes;++pass) for(unsigned i=0;i<(a?a:1);++i){
            expected[events]=p;counts[events++]=variant;
            for(unsigned j=0;j<(b?b:1);++j){expected[events]=q;counts[events++]=42;}
        }
        ConstraintTest::run(program,sim,iterations,tolerance,(variant&4)!=0);
        ++cases;
        used=events=0;
        ConstraintTest::run(program,sim,1,0,false);
        ++cases;
    }
    printf("%u cases\n00ae1a90_TEST PASS\n",cases);
}