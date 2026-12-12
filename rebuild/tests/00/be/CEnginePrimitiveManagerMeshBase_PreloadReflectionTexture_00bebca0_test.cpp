// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "00bebca0.cpp". Codex opened the renderer classes with `#define private public`, which changes the
// decorated names of the private members it records, and bound the row's references back with three linker aliases (no linker pragma
// in a test). The port keeps every member's own access and befriends the fixture instead (the access trick of Codex's 0x00AE1A90
// test), so the recorders carry the row's own decorated names (the case body becomes PreloadFixture::run). CGraphicInfoFrame::CFrameData's constructor is defined directly with
// the body of Codex's FrameCreation::Construct recorder. Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
struct PreloadFixture;
#define private private: friend struct PreloadFixture; private
#define protected protected: friend struct PreloadFixture; protected
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ACCEPTABLEPRELOADMIPMAP
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP
#include "engine/CEnginePrimitiveManagerMeshBase.h"

#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicInfo.h"

#undef protected
#undef private
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00bebca0.cpp"
#endif

typedef CGraphicInfoFrame::CFrameData FrameData;

static unsigned long acceptable;
static unsigned long requested;
static const CGraphicInfoFrame* expected_frame;
static FrameData* loaded_data;
static int acceptable_calls, load_calls, create_calls, forced_calls, delete_calls, faults;
static bool replace_during_creation;
static FrameData* temporary_hold;

unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAcceptablePreloadMipmap(
    unsigned long mipmap, const CGraphicInfoFrame* frame)
{
    if (frame != expected_frame || mipmap != requested) ++faults;
    ++acceptable_calls;
    return acceptable;
}
void FrameData::BeginLoading(unsigned long mipmap, unsigned long flags)
{
    if (mipmap != requested || flags != 0) ++faults;
    ++load_calls;
    loaded_data = this;
}
bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long) const
{
    ++forced_calls;
    return false;
}


// The allocation comes from the actual GetTexture call. Record its constructor
// arguments and hand the empty frame back to the code that adopts the reference.
struct ReplacedReference {
    void Delete() const { ++delete_calls; }
};

struct PreloadFixture {
    static void hold(const CGraphicInfoFrame* frame) { frame->Data.Object = temporary_hold; }
    static bool run(int state, int mode, unsigned long mip, unsigned long threshold, bool initial);
};
// Fixture members the constructed CFrameData's vtables and the row reference; Codex's linked run took them from landed objects. The
// case body never reaches the virtual ones (its frame data images are zero-filled or carry the ReplacedReference table).
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CResource::CResource() {}
CResource::~CResource() {}
CManagedTextureOwner::~CManagedTextureOwner() {}
void CGraphicFrameData::Uninitialise() {}
bool CResource::CanAbortResourceLoad(long) const { return false; }
bool CResource::IsResourceLoaded() const { return false; }
bool CResource::UnloadResource() { return false; }
unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
unsigned long CResource::GetUnloadableMemory() const { return 0; }
void CResource::OnResourceLoadAborted() {}
void CResource::OnResourceLoaded() {}
void CResource::ResetDebugMemoryInUse() {}
void CIVCountedPointeeBase::Delete() const {}
FrameData::~CFrameData() {}
bool FrameData::IsResourceLoaded() const { return false; }
unsigned long FrameData::GetDebugMemoryInUse() const { return 0; }
unsigned long FrameData::GetUnloadableMemory() const { return 0; }
void FrameData::OnResourceLoaded() {}
void FrameData::ReleaseTexture() {}
void FrameData::ResetDebugMemoryInUse() {}
static const unsigned long empty_frame_words[1] = {0};   // an empty CGraphicFrame image (FrameData 0) for the member copy
FrameData::CFrameData(const CGraphicInfoFrame* frame) : Frame(*reinterpret_cast<const CGraphicFrame*>(empty_frame_words)) {
        if (frame != expected_frame) ++faults;
        ++create_calls;
        memset(this, 0, sizeof(FrameData));
        if (replace_during_creation)
            PreloadFixture::hold(frame);
}

// Codex's ListRemove / ListInsert bodies, now also in linked mode (the row calls the landed members).
void CResource::ListRemove()
{
    if (NextResource) {
        if (PrevResource->NextResource == this && NextResource->PrevResource == this) {
            PrevResource->NextResource = NextResource;
            NextResource->PrevResource = PrevResource;
        }
        PrevResource = NextResource = 0;
    }
}
void CResource::ListInsert(CResource* previous, CResource* next)
{
    PrevResource = previous; NextResource = next;
    previous->NextResource = this; next->PrevResource = this;
}

// The external renderer owns these objects. Aligned buffers provide its Win32
// data layout for the release object and avoid unrelated graphics startup.
template<class T> struct FixtureStorage {
    unsigned long words[(sizeof(T) + 3) / 4];
    T* reset() { memset(words, 0, sizeof(words)); return reinterpret_cast<T*>(words); }
};
static FixtureStorage<C3DMeshMaterial> material_storage;
static FixtureStorage<CGraphicDataBank> bank_storage;
static FixtureStorage<CGraphicInfoFrame> frame_storage;
static FixtureStorage<FrameData> data_storage;
static FixtureStorage<CGraphicFrameData> graphic_frame_storage;
static FixtureStorage<CManagedTextureData> managed_storage;
static FixtureStorage<CResourceList> list_storage;
static unsigned long info_words[2 * sizeof(CGraphicInfo) / 4];

bool PreloadFixture::run(int state, int mode, unsigned long mip, unsigned long threshold, bool initial)
{
    C3DMeshMaterial* material = material_storage.reset();
    CGraphicDataBank* bank = bank_storage.reset();
    CGraphicInfoFrame* frame = frame_storage.reset();
    FrameData* data = data_storage.reset();
    CGraphicFrameData* graphic_frame = graphic_frame_storage.reset();
    CManagedTextureData* managed = managed_storage.reset();
    CResourceList* list = list_storage.reset();
    CGraphicInfo* infos = reinterpret_cast<CGraphicInfo*>(info_words);
    memset(info_words, 0, sizeof(info_words));
    bank->GraphicList._M_start = infos; bank->GraphicList._M_finish = infos + 2;
    material->ReflectionMapBankIndex = state == 0 ? 0 : state == 1 ? 2 : 1;
    infos[1].Bank = bank; infos[1].Frames = state == 2 ? 0 : frame;
    frame->GraphicInfo = infos + 1;
    const bool exists = state == 5 || state == 6;
    const bool ready = state == 6;
    frame->Data.Object = exists ? data : 0;
    data->IVRefCount = state == 7 ? 1 : 2;
    void* delete_table[2] = {0};
    if (state == 7) {
        typedef void (ReplacedReference::*DeleteSlot)() const;
        DeleteSlot release = &ReplacedReference::Delete;
        if (sizeof(release) != sizeof(delete_table[1])) return false;
        memcpy(delete_table + 1, &release, sizeof(release));
        void** vptr = delete_table;
        memcpy(data, &vptr, sizeof(vptr));
    }
    data->Frame.FrameData = ready ? graphic_frame : 0;
    data->CurrentMipmapLevel = 2;
    data->TouchedMipmapLevel = (mode & 1) ? 1 : 4;
    data->TouchedFrame = (mode & 2) ? 0 : 1;
    unsigned long before_frame = data->TouchedFrame;
    signed char before_level = data->TouchedMipmapLevel;
    bank->ResourceList.CurrentFrame = 1;
    data->ResourceList = (mode & 4) ? list : 0;
    data->ManagedTexture.Data.Object = (mode & 8) ? managed : 0;
    managed->ResourceList = list;
    list->CurrentFrame = 19;
    list->Head.PrevResource = list->Head.NextResource = &list->Head;
    data->LastUsedFrame = managed->LastUsedFrame = (mode & 16) ? 19 : 18;

    expected_frame = frame; requested = mip; acceptable = threshold;
    acceptable_calls = load_calls = create_calls = forced_calls = delete_calls = faults = 0;
    loaded_data = 0; temporary_hold = data; replace_during_creation = state == 4 || state == 7;
    bool failed = initial;
    CEnginePrimitiveManagerMeshBase::PreloadReflectionTexture(material, mip, failed, bank);

    bool looked_up = state >= 3;
    bool touch = ready && (before_frame != 1 || mip <= (unsigned long)before_level);
    bool touch_data = touch && (mode & 4) && mip <= 2 && !(mode & 16);
    bool touch_managed = touch && (mode & 8) && !(mode & 16);
    CResource* first = touch_managed ? static_cast<CResource*>(managed) :
                       touch_data ? static_cast<CResource*>(data) : &list->Head;
    CResource* last = touch_data ? static_cast<CResource*>(data) :
                      touch_managed ? static_cast<CResource*>(managed) : &list->Head;
    int expected_load = looked_up && (!ready || mip < 2);
    bool ok = !faults && !forced_calls && acceptable_calls == (int)looked_up &&
        create_calls == (int)(looked_up && !exists) && load_calls == expected_load &&
        failed == (initial || (looked_up && (!ready || threshold < 2))) &&
        data->TouchedFrame == (touch ? 1UL : before_frame) &&
        data->TouchedMipmapLevel == (touch && mip < (unsigned long)before_level ? (signed char)mip : before_level) &&
        delete_calls == (int)(state == 7) &&
        data->IVRefCount == (state == 7 ? 0UL : state == 4 ? 1UL : 2UL) &&
        list->Head.NextResource == first && list->Head.PrevResource == last;
    if (expected_load && static_cast<CIVCountedPointeeBase*>(loaded_data) != frame->Data.Object)
        ok = false;
    if (looked_up && !exists) {
        ::operator delete(frame->Data.Object);
        frame->Data.Object = 0;
    }
    return ok;
}
int main()
{
    int cases = 0;
    for (int state = 0; state < 8; ++state)
        for (int mode = 0; mode < 32; ++mode)
            for (unsigned long mip = 0; mip < 5; ++mip)
                for (unsigned long threshold = 0; threshold < 4; ++threshold)
                    for (int prior = 0; prior < 2; ++prior) {
                        if (!PreloadFixture::run(state,mode,mip,threshold,prior != 0)) {
                            printf("failed state=%d mode=%d mip=%lu threshold=%lu initial=%d\n",state,mode,mip,threshold,prior);
                            return 1;
                        }
                        ++cases;
                    }
    printf("%d cases\n00bebca0_TEST PASS\n", cases);
    return 0;
}