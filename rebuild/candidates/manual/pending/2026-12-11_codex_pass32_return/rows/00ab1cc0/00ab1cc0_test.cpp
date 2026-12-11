#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?BuildBoneInfoTree@C3DAnimationBuilder@@AAE?AV?$CCountedPointer@VCBoneInfo@C3DAnimationBuilder@@@@ABVC3DMesh2@@AAV?$CArray@V?$CCountedPointer@VCBoneInfo@C3DAnimationBuilder@@@@@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the overflow member calls the original nontrivial range copy and fill helpers out of line. Both helpers and the 218-byte overflow copy are independently graded.
// FableWin 034872A0 identifies the mesh overload. Its landed caller uses this shared body.
#define FABLE_RETAIL_C3DANIMATIONBUILDER_BASE
#define FABLE_RETAIL_C3DBONE2_PEEK
#define FABLE_RETAIL_C3DMESH2_BONES
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_ANIMATION_BUILDER_LONG_DISTANCE_PASS30
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DONOR_PASS26
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CARRAY_INDEX_ASSERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_POSTMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DETERMINANT
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/C3DAnimationBuilder.h"

#define FABLE_RETAIL_MESH_ANIMATION_TREE_PASS30
#include "engine/C3DBone2.h"
#include "engine/C3DMesh2.h"
#include "fable_assert.h"
// Inline-budget: the overflow member calls the original nontrivial range copy and fill helpers out of line. Both helpers and the 218-byte overflow copy are independently graded.
#else
#include "00ab1cc0.cpp"
#endif
#include "engine/N3DAnimationBuilder_COutputAnimation.h"
static void check(bool condition, const char* why) {
    if (!condition) { fprintf(stderr, "%s\n", why); exit(1); }
}

struct StringRecord { const CCharString* object; const char* text; };
static StringRecord strings[256];
static int stringCount;
static int findString(const CCharString* value) {
    for (int i=0; i<stringCount; ++i) if (strings[i].object == value) return i;
    check(false, "unregistered string"); return 0;
}
static void newString(const CCharString* value, const char* text) {
    check(stringCount < 256, "string fixture capacity");
    strings[stringCount].object = value; strings[stringCount++].text = text;
}
CCharString::CCharString() : PStringData(0) { newString(this, ""); }
CCharString::CCharString(const char* text, long) : PStringData(0) { newString(this,text); }
CCharString::CCharString(const CCharString& value) : PStringData(0) { newString(this, strings[findString(&value)].text); }
const CCharString& CCharString::operator=(const CCharString& value) {
    strings[findString(this)].text = strings[findString(&value)].text; return *this;
}
CCharString::~CCharString() { int i=findString(this); strings[i]=strings[--stringCount]; }

class CSimpleMemoryPool {};
class C3DAnimationSequence {};
typedef C3DAnimationBuilder::CBoneInfo Bone;

typedef N3DAnimationBuilder::COutputAnimation Output;

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
C3DAnimationBuilder::C3DAnimationBuilder() {}
static int released;
C3DAnimationBuilder::CBoneInfo::~CBoneInfo() { ++released; }


unsigned long C3DAnimationBuilder::BuildMeshAnimation(Output&, const C3DAnimationSequence*,
    unsigned long, const C3DMesh2& mesh, bool, CSimpleMemoryPool&)
{
    CArray<CCountedPointer<Bone> > bones;
    bones.push_back(CCountedPointer<Bone>(new Bone));
    int before = released;
    CCountedPointer<Bone> root = BuildBoneInfoTree(mesh, bones);
    check(released == before + 1, "clearing the incoming bone list");
    check(bones.size() == mesh.BoneCount, "all bones collected");
    if (!mesh.BoneCount) {
        check(root.IsNull(), "empty tree");
        return 0;
    }
    check(root.Get() == bones[0].Get(), "first root selected");
    for (unsigned long i = 0; i < bones.size(); ++i) {
        const Bone& bone = *bones[i];
        check(bone.Index == i, "bone index");
        check(bone.OriginalNoChildren == mesh.Bones[i].OriginalNoChildren, "original child count");
        check(!strcmp(strings[findString(&bone.Name)].text, mesh.BoneNameData + mesh.BoneNameIndices[i]), "bone name");
        unsigned int child = 0;
        for (unsigned long j = i + 1; j < bones.size(); ++j)
            if (mesh.Bones[j].Parent == (long)i) {
                check(bone.Children[child++].Get() == bones[j].Get(), "parent link or sibling order");
            }
        check(bone.Children.size() == child, "child count");
    }
    return bones.size();
}

int main()
{
    char names[] = "first\0second\0third\0fourth\0fifth";
    unsigned short offsets[] = {0,6,13,19,26};
    long parents[] = {-1,0,0,1,-1};
    C3DBone2 source[5];
    for (int i = 0; i < 5; ++i) {
        source[i].Parent = parents[i];
        source[i].OriginalNoChildren = (unsigned char)(10+i);
    }
    C3DMesh2 mesh;
    mesh.BoneNameData=names;
    mesh.BoneNameIndices=offsets;
    mesh.Bones=source;
    C3DAnimationBuilder builder;
    Output output;
    CSimpleMemoryPool pool;
    for (unsigned long count=0; count <= 5; ++count) {
        mesh.BoneCount=count;
        int before=released;
        check(builder.BuildMeshAnimation(output,0,0,mesh,false,pool)==count, "return value");
        check(released-before == (int)count+1, "bone ownership");
    }
    check(stringCount==0, "string ownership");
    puts("00ab1cc0_TEST PASS");
    return 0;
}

#ifndef FABLE_PORTABLE
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long)
{
    check(false, "unreachable retail assertion arm");
    return false;
}
#endif
