// C3DAnimation2::C3DAnimation2() -- an empty animation without data, with a memory pool of its own (256 blocks, 4096 bytes)
// Leaf: ??0C3DAnimation2@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4EE10, 175 bytes; class tables 0x0129D548 (C3DAnimationStats) and 0x0129D534 (CMovableResource, +0x2C).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: C3DAnimationStats's constructor 0x00A4EB00, malloc 0x00BFEA0E (the end node of InstanceList), operator new 0x00BFEA1A, CSimpleMemoryPool's constructor
//   0x00A5C570, CCountedPointer<CSimpleMemoryPool>::Reset 0x00A52BE0.
// Shape: FrameCount, SamplesPerSecond and AnimType are set in the body, after the members' zeros.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_INSTANCELIST
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBaseObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DAnimation2.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMovableResourceMemoryPool.h"

C3DAnimation2::C3DAnimation2()
    : MemoryPool(0), MemoryHandle(-1), SequenceCount(0), Sequences(0), SequenceDataBufferSize(0),
      SequenceDataBuffer(0), BoneMask(0), RigidBoneMask(0), RigidBonePositions(0), LockedFromMemMemoryRelocation(false)
{
    FrameCount = 0;
    SamplesPerSecond = 0;
    AnimType = ANIMTYPE_BASE;
    Allocator.Reset(new CSimpleMemoryPool(256, 4096));
}
