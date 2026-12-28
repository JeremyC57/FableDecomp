#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_ALLOCATED_SIZE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE_ENUM_PASS23
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_RESET
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_FREEALL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL_COMPLETE
#define FABLE_RETAIL_CMEMORYALLOCATOR_ALIGNED
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_GFPSIZEOF_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_ROTATE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_SIZEOF
#define FABLE_RETAIL_C3DANIMATION2_ALLOCATION
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimation2.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMemoryAllocator.h"
#include "engine/CQuaternion.h"
#ifndef FABLE_MESH_CHECK_ADDRESS
#define FABLE_MESH_CHECK_ADDRESS 0x00a25970
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a25970
#include "../src/compiled/00/a2/C3DAnimationInfo_C3DAnimationInfo_00a25970.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a25b20
#include "../src/compiled/00/a2/C3DAnimationInfoCAnimationData_Sizeof_00a25b20.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a265b0
#include "../src/compiled/00/a2/C3DAnimationInfo_Sizeof_00a265b0.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a26290
#include "../src/compiled/00/a2/C3DAnimationInfoCAnimationData_UpdateSize_00a26290.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a4c1c0
#include "../src/compiled/00/a4/C3DAnimation2_Sizeof_00a4c1c0.cpp"
#endif
#if FABLE_MESH_CHECK_ADDRESS != 0x00a5c5e0
#include "../src/compiled/00/a5/CSimpleMemoryPool_CalculateMemoryAllocatedByPool_00a5c5e0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>

static C3DAnimationInfo::CAnimationData* active;
static unsigned sets, deletes;
static const CResource* latest;
static unsigned animationCalls, fileCalls;
static CSimpleMemoryPool::CMemoryBlock* firstBlock;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
C3DAnimationStats::C3DAnimationStats() {}
C3DAnimationStats::~C3DAnimationStats() {}
C3DAnimation2::C3DAnimation2() : Allocator(new CSimpleMemoryPool(0,0)) { Allocator->FirstMemoryBlock=firstBlock; }
C3DAnimation2::~C3DAnimation2() {}
C3DVector C3DAnimation2::GetMovementOffsetAtTime(float) const { abort(); return C3DVector(); }
C3DVector C3DAnimation2::GetMovementAtTime(float) const { abort(); return C3DVector(); }
bool C3DAnimation2::HasRotation() const { abort(); return false; }
CQuaternion C3DAnimation2::GetRotationAtTime(float) const { abort(); return CQuaternion(); }
void C3DAnimation2::GetDeltaMovement(CMatrix3x4&,float,float) const { abort(); }
void C3DAnimation2::RelocateData(long,void*,void*,long) { abort(); }
bool C3DAnimation2::CanRelocateData(long) const { abort(); return false; }
// The pool's own functions come from the row's file, which holds the whole pool. No test here lets it allocate or free a block.
void* __fastcall CMemoryAllocator::AllocateAligned(unsigned long, long) { abort(); return 0; }
void __fastcall CMemoryAllocator::DeallocateAligned(void*) { abort(); }

unsigned long CBankFileAsyncData::Sizeof() const { ++fileCalls; return 31; }
CMeshDataBankEntry::CMeshDataBankEntry(unsigned long i, CMeshDataBank* bank) : Bank(bank), Index(i) {}

void CMeshDataBankEntry::FreeDeviceSpecificResources() { abort(); }
C3DAnimationInfo::C3DAnimationInfo(unsigned long, unsigned long i, CMeshDataBank* bank)
    : CMeshDataBankEntry(i,bank), Data(active) {}

void C3DAnimationInfo::Reset() { abort(); }

void CIVCountedPointeeBase::Delete() const { ++deletes; }
CResource::CResource() : ResourceList(0), PrevResource(0), NextResource(0),
    ResourceSize(0), LastUsedFrame(0) { IVRefCount=1; }
CResource::~CResource() {}
bool CResource::UnloadResource() { abort(); return false; }
unsigned long CResource::GetUnloadableMemory() const { abort(); return 0; }
bool CResource::IsResourceLoaded() const { abort(); return false; }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); return false; }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); return 0; }
void CResource::ResetDebugMemoryInUse() { abort(); }
void CResource::SetResourceSize(unsigned long n) { ResourceSize=n; latest=this; ++sets; }

C3DAnimationInfo::CAnimationData::CAnimationData(const C3DAnimationInfo* owner) : AnimInfo(owner) {}
C3DAnimationInfo::CAnimationData::~CAnimationData() {}
bool C3DAnimationInfo::CAnimationData::IsResourceLoaded() const { abort(); return false; }
void C3DAnimationInfo::CAnimationData::OnResourceLoaded() { abort(); }
bool C3DAnimationInfo::CAnimationData::UnloadResource() { abort(); return false; }

namespace std {
static const bool _S_rb_tree_red=false, _S_rb_tree_black=true;
template <class _Dummy>
void __cdecl _Rb_global<_Dummy>::_Rotate_left(_Rb_tree_node_base* x, _Rb_tree_node_base*& root)
{
    _Rb_tree_node_base* y = x->_M_right;
    x->_M_right = y->_M_left;
    if (y->_M_left != 0)
        y->_M_left->_M_parent = x;
    y->_M_parent = x->_M_parent;

    if (x == root)
        root = y;
    else if (x == x->_M_parent->_M_left)
        x->_M_parent->_M_left = y;
    else
        x->_M_parent->_M_right = y;
    y->_M_left = x;
    x->_M_parent = y;
}
template <class _Dummy>
void __cdecl _Rb_global<_Dummy>::_Rotate_right(_Rb_tree_node_base* x, _Rb_tree_node_base*& root)
{
    _Rb_tree_node_base* y = x->_M_left;
    x->_M_left = y->_M_right;
    if (y->_M_right != 0)
        y->_M_right->_M_parent = x;
    y->_M_parent = x->_M_parent;

    if (x == root)
        root = y;
    else if (x == x->_M_parent->_M_right)
        x->_M_parent->_M_right = y;
    else
        x->_M_parent->_M_left = y;
    y->_M_right = x;
    x->_M_parent = y;
}
template <class _Dummy> void __cdecl
_Rb_global<_Dummy>::_Rebalance(_Rb_tree_node_base* __x, _Rb_tree_node_base*& __root)
{
    __x->_M_color = _S_rb_tree_red;
    while (__x != __root && __x->_M_parent->_M_color == _S_rb_tree_red) {
        if (__x->_M_parent == __x->_M_parent->_M_parent->_M_left) {
            _Rb_tree_node_base* __y = __x->_M_parent->_M_parent->_M_right;
            if (__y && __y->_M_color == _S_rb_tree_red) {
                __x->_M_parent->_M_color = _S_rb_tree_black;
                __y->_M_color = _S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                __x = __x->_M_parent->_M_parent;
            }
            else {
                if (__x == __x->_M_parent->_M_right) {
                    __x = __x->_M_parent;
                    _Rotate_left(__x, __root);
                }
                __x->_M_parent->_M_color = _S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                _Rotate_right(__x->_M_parent->_M_parent, __root);
            }
        }
        else {
            _Rb_tree_node_base* __y = __x->_M_parent->_M_parent->_M_left;
            if (__y && __y->_M_color == _S_rb_tree_red) {
                __x->_M_parent->_M_color = _S_rb_tree_black;
                __y->_M_color = _S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                __x = __x->_M_parent->_M_parent;
            }
            else {
                if (__x == __x->_M_parent->_M_left) {
                    __x = __x->_M_parent;
                    _Rotate_right(__x, __root);
                }
                __x->_M_parent->_M_color = _S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                _Rotate_left(__x->_M_parent->_M_parent, __root);
            }
        }
    }
    __root->_M_color = _S_rb_tree_black;
}
}

int main() {
    for (unsigned i=0;i<128;++i) {
        CSimpleMemoryPool::CMemoryBlock tail(0,i*9263UL), head(0,0xffe00000UL+i*0x10000UL);
        head.NextBlock=&tail;
        firstBlock=i%3==0?0:(i%3==1?&tail:&head);
        unsigned long animationSize=sizeof(C3DAnimation2);
        if(firstBlock) animationSize+=tail.BlockSize;
        if(firstBlock==&head) animationSize+=head.BlockSize;
        C3DAnimationInfo::CAnimationData payload(0);
        CCountedPointer<C3DAnimation2> sample(new C3DAnimation2);
        if(sample->Sizeof()!=animationSize) return 1;
        active=(i%2)?&payload:0;
        unsigned count=i%33;
        {
            if(i%4) payload.SharedAnimation=sample;
            for(unsigned j=0;j<count;++j) {
                const unsigned long key=(j*19+i)%37;
                if (!payload.Animations.insert(std::pair<const unsigned long,CCountedPointer<C3DAnimation2> >(key,sample)).second) return 2;
            }
            const unsigned long expected=28+count*(12+animationSize)+(i%4?animationSize:0);
            C3DAnimationInfo entry(0,i,0);
            if(payload.Sizeof()!=expected || entry.Sizeof()!=24+(active?expected:0) || payload.Animations.size()!=count) return 3;
            payload.ResourceSize=0xaaba0000+i;
            payload.UpdateSize();
            if(sets!=i+1 || latest!=&payload || payload.ResourceSize!=expected) return 4;
        }
        if(payload.IVRefCount!=(active?0u:1u))return 5;
    }
    if(deletes!=64 || fileCalls) return 6;
    puts("PASS 128 real animation trees, intrusive lifetimes and variable memory-pool chains");
#if FABLE_MESH_CHECK_ADDRESS == 0x00a25970
    puts("00a25970_TEST PASS");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a25b20
    puts("00a25b20_TEST PASS");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a265b0
    puts("00a265b0_TEST PASS");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a26290
    puts("00a26290_TEST PASS");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a4c1c0
    puts("PASS_00a4c1c0");
#elif FABLE_MESH_CHECK_ADDRESS == 0x00a5c5e0
    puts("POOLSUM_OK");
#endif
    return 0;
}
