#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFFLOATTOCHARSTRING
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/C3DSkeletalMorph.h"
#include "engine/fable_script_text.h"
void FABLE_FASTCALL GFSaveSkeletalMorphTargetToFile(CAFile&,const C3DSkeletalMorphTarget&);
#else
#include "0088ac90.cpp"
#endif
#include "engine/CFileInformation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void require(bool test) { if (!test) abort(); }
struct StringSlot { const CCharString* object; char value[192]; };
static StringSlot strings[64];
static unsigned active;
static StringSlot& slot(const CCharString* object) {
    for (unsigned i=0;i<64;++i) if (strings[i].object==object) return strings[i];
    abort(); return strings[0];
}
static void construct(const CCharString* object,const char* text) {
    StringSlot& s=slot(0); s.object=object;
    require(strlen(text)<sizeof(s.value)); strcpy(s.value,text); ++active;
}
CCharString::CCharString() { construct(this,""); }
CCharString::CCharString(const char* text,long length) { require(length==-1); construct(this,text); }
CCharString::CCharString(const CCharString& other) { construct(this,slot(&other).value); }
CCharString::~CCharString() { slot(this).object=0; --active; }
const CCharString& CCharString::operator=(const char* text) {
    require(strlen(text)<sizeof(strings[0].value)); strcpy(slot(this).value,text); return *this;
}
const CCharString& CCharString::operator=(const CCharString& other) {
    if (this!=&other) *this=slot(&other).value;
    return *this;
}
const CCharString& CCharString::operator+=(const CCharString& suffix) {
    StringSlot& dest=slot(this);
    require(strlen(dest.value)+strlen(slot(&suffix).value)<sizeof(dest.value));
    strcat(dest.value,slot(&suffix).value); return *this;
}
CCharString FABLE_FASTCALL operator+(const CCharString& lhs,const char* rhs) {
    char buf[192]; require(strlen(slot(&lhs).value)+strlen(rhs)<sizeof(buf));
    strcpy(buf,slot(&lhs).value); strcat(buf,rhs); return CCharString(buf);
}
static double requested[24];
static unsigned calls,components;
CCharString FABLE_FASTCALL GFFloatToCharString(double value,long precision) {
    require(precision==6 && calls<components && value==requested[calls]); ++calls;
    char val[64]; sprintf(val,"%.*f",int(precision),value);
    char* end=val+strlen(val);
    while (end>val+1 && end[-1]=='0' && end[-2]!='.') *--end=0;
    return CCharString(val);
}
void CCharString::SaveToFile(CAFile& file) const {
    const char* value=slot(this).value; file.Write(value,strlen(value),0);
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
bool CAFile::IsIOFinished() const { abort(); return false; }
long CAFile::GetAlignment() const { abort(); return 0; }
CFileInformation CAFile::GetFileInformation() { abort(); }
class OutputFile : public CAFile {
public:
    unsigned length,writes;
    char buffer[1024];
    OutputFile() : length(0),writes(0) { buffer[0]=0; }
    void Write(const void* src,long bytes,CASuspendableProcess* process) {
        require(!process && bytes>0 && length+bytes<sizeof(buffer));
        memcpy(buffer+length,src,bytes); length+=bytes; buffer[length]=0; ++writes;
    }
    void Open(const CWideString&,FileAccessType,unsigned long) { abort(); }
    void Close() { abort(); }
    void Read(void*,long,CASuspendableProcess*) { abort(); }
    void SetPosition(long) { abort(); }
    void MovePosition(long) { abort(); }
    long GetPosition() const { abort(); return 0; }
    void SetLength(long) { abort(); }
    long GetLength() const { abort(); return 0; }
    bool IsOpen() const { abort(); return false; }
    CWideString GetPathname() const { abort(); }
    CAFile* Clone() const { abort(); return 0; }
};

C3DSkeletalBoneMorph::C3DSkeletalBoneMorph(const CCharString& name,const C3DVector& scaling)
    : BoneName(name),BoneNameCRC(0),Scaling(scaling) {}
void C3DSkeletalMorphTarget::Initialise(const CCharString& name,const CArray<C3DSkeletalBoneMorph>& source) {
    Name=name;
    for (unsigned i=0;i<source.size();++i) BoneMorphs.push_back(source[i]);
}
namespace std {
template<> vector<C3DSkeletalBoneMorph>::~vector() { _Destroy(this->_M_start,this->_M_finish); }
}

struct Value { float number; const char* expected; };
static const Value values[]={{0,"0.0"},{1,"1.0"},{-1.5f,"-1.5"},{0.125f,"0.125"},
                            {13.75f,"13.75"},{-4096,"-4096.0"},{0.000001f,"0.000001"},{9.875f,"9.875"}};
static const char* names[]={"","Pelvis","Left Hand","R_Ankle","Spine:1"};
static unsigned totalWrites,totalComponents;
static void exercise(unsigned seed) {
    CArray<C3DSkeletalBoneMorph> bones;
    C3DSkeletalMorphTarget target;
    char expected[1024]="#Start_Bone_data\r\n";
    unsigned count=seed%9; calls=0; components=count*3;
    for (unsigned i=0;i<count;++i) {
        const char* name=names[(seed/3+i)%5];
        const Value& x=values[(seed+i)%8];
        const Value& y=values[(seed/5+3*i)%8];
        const Value& z=values[(seed/17+5*i)%8];
        requested[3*i]=x.number; requested[3*i+1]=y.number; requested[3*i+2]=z.number;
        bones.push_back(C3DSkeletalBoneMorph(CCharString(name),C3DVector(x.number,y.number,z.number)));
        sprintf(expected+strlen(expected),"%s: %s, %s, %s;\r\n",name,x.expected,y.expected,z.expected);
    }
    strcat(expected,"#End_bone_data\r\n");
    target.Initialise(CCharString("target"),bones);
    OutputFile out;
    GFSaveSkeletalMorphTargetToFile(out,target);
    require(!strcmp(expected,out.buffer) && out.writes==count+2 && calls==components);
    totalWrites+=out.writes; totalComponents+=calls;
}
int main() {
    for (unsigned s=0;s<2048;++s) { exercise(s); require(active==0); }
    printf("2048 complete files, %u writes, %u ordered XYZ components\n",totalWrites,totalComponents);
    puts("0088ac90_TEST PASS"); return 0;
}
