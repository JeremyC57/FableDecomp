#include <stdio.h>
#include <string.h>
#include "engine/CBaseClassNonCopyable.h"
#define private public
#define protected public
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_RENDER2D_PASS32
#define FABLE_RETAIL_PROJECT_TEXT_PASS27
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PORTABLE_NEW_PASS23
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADDTYPED
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_SETTERS_ALPHAFLOAT
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTODISTANCE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTOZ
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_CLOTH2D
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_ALPHAMASK
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT

#undef private
struct TextFixture;
#define private private: friend struct ::TextFixture; private
#include "engine/CResource.h"
#undef private
#define private public
#include "engine/CGraphicFrame.h"
#include "engine/CManagedTextureOwner.h"
#include "engine/CManagedTexture.h"
#undef private
#define private private: friend struct ::TextFixture; private
#include "engine/CGraphicInfoFrame.h"
#undef private
#define private public
#include "engine/CEngineRenderEnums.h"
#include "engine/CEngineInternalPrimitiveText.h"
#include "engine/CEnginePrimitiveManagerText.h"
#include "engine/CEngineSubPrimitiveRenderer.h"
#include "engine/CEngineSubPrimitiveText.h"
#include "engine/CEnginePrimitiveRenderer2D.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
#include "engine/CEnginePrimitive2DViewportManager.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicInfo.h"

#include "engine/CGraphicFrame.h"

#include "engine/CEngineSubPrimitiveChain.h"
#undef private
#undef protected


namespace NEngineInternal {
    CEnginePrimitiveRenderer2D* GPPrimitiveRenderer2D;
    CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo;
    CEngineResourceManager* GPResourceManager;
    CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer;
}

template<class T> struct Storage {
    unsigned long words[(sizeof(T)+3)/4];
    T* reset() { memset(words,0,sizeof(words)); return reinterpret_cast<T*>(words); }
};
typedef CGraphicInfoFrame::CFrameData FrameData;
static Storage<CEngineInternalPrimitive2DText> original_store;
static Storage<CEngineSubPrimitiveText> sub_store;
static Storage<CEnginePrimitiveManagerText> manager_store;
static Storage<CEnginePrimitiveRenderer2D> renderer_store;
static Storage<CEnginePrimitiveTypeInfo> type_store;
static Storage<CEngineSubPrimitiveRenderer> queue_store;
static Storage<CEnginePrimitive2DViewportManager> viewport_store;
static Storage<CEngineResourceManager> resources_store;
static Storage<CGraphicDataBank> bank_store;
static Storage<CGraphicInfoFrame> frame_store;
static Storage<FrameData> data_store;
static Storage<CGraphicFrameData> graphic_store;
static Storage<CResourceList> list_store;
static Storage<CManagedTextureData> managed_store;
static Storage<CEngineSubPrimitiveChain> chain_store;
static unsigned long info_words[2*sizeof(CGraphicInfo)/4];
static CEngineInternalPrimitive2DText* original;
static CEngineSubPrimitiveText* subprim;
static CEnginePrimitiveManagerText* manager;
static CGraphicInfoFrame* expected_frame;
static CGraphicFrameData* graphic_data;
static FrameData* frame_data;
static bool force_success;
static int faults,allocations,assignments,sorts,adds,constructs,loads,forces;
static unsigned mode_id;
static const CTexture* expected_mask;
static CWideStringData* expected_string;
static unsigned long expected_type;
static float expected_z;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CWideString::CWideString() : PStringData(0) {}
inline CWideString::~CWideString() {}
inline const CWideString& CWideString::operator=(const CWideString& other)
{
    if (this!=&subprim->Text || &other!=&original->Text || assignments || PStringData) ++faults;
    ++assignments;
    PStringData=other.PStringData;
    return *this;
}
inline void* __fastcall CEngineSubPrimitiveBase::operator new(unsigned int size)
{
    if (size!=sizeof(CEngineSubPrimitiveText) || allocations) ++faults;
    ++allocations;
    memset(subprim,0xa5,sizeof(*subprim));
    return subprim;
}
inline void __fastcall CEngineSubPrimitiveBase::operator delete(void*) {}
inline float CEnginePrimitiveRenderer2D::Layer2DToSortDistance(EEngine2DLayer layer)
{
    if (this!=NEngineInternal::GPPrimitiveRenderer2D || layer!=original->Layer || !assignments) ++faults;
    ++sorts;
    return expected_z;
}
inline void CEngineSubPrimitiveRenderer::AddSubPrimitive(ESubPrimitiveType type, CEngineSubPrimitiveBase* sub, float z, CEnginePrimitiveManager* owner)
{
    if (this!=NEngineInternal::GPSubPrimitiveRenderer || sub!=subprim || owner!=manager ||
        (unsigned)type!=expected_type || z!=expected_z || sorts!=1 || subprim->Parent!=original ||
        subprim->NextSubPrimitive || subprim->Pos.X!=original->Pos.X || subprim->Pos.Y!=original->Pos.Y ||
        subprim->Pos.Z!=0 || subprim->Scale!=original->Scale ||
        memcmp(&subprim->Colour,&original->Colour,sizeof(original->Colour)) ||
        subprim->Font!=original->Font || subprim->Mask!=expected_mask ||
        subprim->Text.PStringData!=expected_string || subprim->Alpha!=original->Colour.A || subprim->RenderFlags!=1)
        ++faults;
    ++adds;
}
// Mirror only the fixture storage. Keep private methods at their native access.
struct DataLayout : CManagedTextureOwner {
    CGraphicFrame Frame;
    CManagedTexture ManagedTexture, LoadingManagedTexture;
    CCountedPointer<CBankFileAsyncData> FileData;
    signed char CurrentMipmapLevel, LoadingMipmapLevel, TouchedMipmapLevel;
    unsigned long TouchedFrame;
    const CGraphicInfoFrame* GraphicInfoFrame;
};
typedef char DataSizeCheck[sizeof(DataLayout)==sizeof(FrameData)?1:-1];
struct FrameLayout {
    unsigned long base;
    unsigned short number;
    signed char mip;
    unsigned char padding;
    CGraphicInfoFrame::CFrameData* data;
    CGraphicInfo* info;
};
typedef char FrameSizeCheck[sizeof(FrameLayout)==sizeof(CGraphicInfoFrame)?1:-1];
static FrameLayout& currentFrame() { return *reinterpret_cast<FrameLayout*>(expected_frame); }
#ifndef FABLE_TEST_TEXT_CTOR
inline CEngineSubPrimitiveText::CEngineSubPrimitiveText(CEngineInternalPrimitiveText* parent)
    : CEngineSubPrimitiveBase(parent) {}
#endif
inline void FrameData::BeginLoading(unsigned long level,unsigned long flags)
{
    if (level || flags!=1 || this!=currentFrame().data) ++faults;
    ++loads;
}
inline bool CGraphicInfoFrame::InternalGetFrameForcedLoading(unsigned long flags) const
{
    if (this!=expected_frame || flags!=1 || !loads) ++faults;
    ++forces;
    if (force_success) Data->Frame.FrameData=graphic_data;
    return force_success;
}
inline void CGraphicFrameData::Uninitialise() { ++faults; }
inline CGraphicInfoFrame::CFrameData::CFrameData(const CGraphicInfoFrame* frame)
{
    if (frame!=expected_frame) ++faults;
    ++constructs;
    memset(this,0,sizeof(CGraphicInfoFrame::CFrameData));
}

#ifndef FABLE_TEST_TEXT_CTOR
inline void CResource::ListRemove()
{
    if (NextResource) {
        if (PrevResource->NextResource == this && NextResource->PrevResource == this) {
            PrevResource->NextResource = NextResource;
            NextResource->PrevResource = PrevResource;
        }
        PrevResource = NextResource = 0;
    }
}
inline void CResource::ListInsert(CResource* previous, CResource* next)
{
    PrevResource = previous; NextResource = next;
    previous->NextResource = this; next->PrevResource = this;
}


#endif
static bool run(int state,unsigned mode, bool enable,unsigned char alpha)
{
    using namespace NEngineInternal;
    original=original_store.reset(); subprim=sub_store.reset(); manager=manager_store.reset();
    GPPrimitiveRenderer2D=renderer_store.reset(); GPPrimitiveTypeInfo=type_store.reset();
    GPResourceManager=resources_store.reset(); GPSubPrimitiveRenderer=queue_store.reset();
    CEnginePrimitive2DViewportManager* viewport=viewport_store.reset();
    CGraphicDataBank* bank=bank_store.reset(); expected_frame=frame_store.reset();
    graphic_data=graphic_store.reset(); frame_data=data_store.reset();
    CResourceList* list=list_store.reset();
    CManagedTextureData* managed=managed_store.reset();
    CGraphicInfo* infos=reinterpret_cast<CGraphicInfo*>(info_words);
    memset(info_words,0,sizeof(info_words));
    expected_type=mode%6; expected_z=(float)((int)mode-15)*1.25f;
    original->Layer=(EEngine2DLayer)(mode%4);
    original->Pos.X=-13.25f*mode; original->Pos.Y=0.375f*(mode+1);
    original->Pos.Z=37; original->Scale=mode+0.125f;
    original->Colour.R=mode+84; original->Colour.B=mode+12; original->Colour.G=mode+3; original->Colour.A=alpha;
    original->Font=(mode&1)?reinterpret_cast<CFontBank*>(&original_store):0;
    expected_string=(mode&2)?reinterpret_cast<CWideStringData*>(&viewport_store):0;
    original->Text.PStringData=expected_string;
    GPPrimitiveRenderer2D->Enable2DLayer[original->Layer]=enable;
    GPPrimitiveTypeInfo->PrimitiveManagers[33]=viewport;
    viewport->AlphaMaskInfo.AlphaMaskBankIndex=(state==0)?0:1;
    viewport->AlphaMaskInfo.AlphaMaskBank=(state==1)?0:bank;
    GPResourceManager->GraphicBanks[0]=bank;
    bank->GraphicList._M_start=infos; bank->GraphicList._M_finish=infos+2;
    infos[1].Bank=bank; infos[1].Frames=expected_frame;
    currentFrame().info=infos+1;
    bool loaded=state>=6;
    bool missing=state==2 || state==3;
    bool exists=!missing;
    force_success=state==3 || state==5;
    CTexture* texture=(mode&4)?reinterpret_cast<CTexture*>(&manager_store):0;
    graphic_data->PTexture.Data=texture; graphic_data->ReferenceCount=3;
    currentFrame().data=exists?frame_data:0;
    DataLayout* fields = reinterpret_cast<DataLayout*>(frame_data);
    fields->Frame.FrameData=loaded?graphic_data:0;
    fields->CurrentMipmapLevel=state==7?2:0;
    fields->TouchedFrame=(mode&8)?0:1;
    fields->TouchedMipmapLevel=(mode&16)?-1:4;
    frame_data->ResourceList=(mode&2)?list:0;
    fields->ManagedTexture.Data.Object=(mode&1)?managed:0;
    managed->ResourceList=list;
    list->CurrentFrame=19; bank->ResourceList.CurrentFrame=1;
    list->Head.PrevResource=list->Head.NextResource=&list->Head;
    frame_data->LastUsedFrame=managed->LastUsedFrame=(mode&4)?19:18;
    expected_mask=(loaded || force_success)?texture:0;
    allocations=assignments=sorts=adds=constructs=loads=forces=faults=0;
    manager->CEnginePrimitiveManagerText::Render2DPrimitive(*original,*chain_store.reset(),(ESubPrimitiveType)expected_type);
    bool visible=enable&&alpha;
    bool read_mask=visible&&state>=2;
    bool ok=!faults && allocations==(int)visible && assignments==(int)visible && sorts==(int)visible && adds==(int)visible &&
        constructs==(int)(read_mask&&missing) && loads==(int)(read_mask&&(!loaded || state==7)) &&
        forces==(int)(read_mask&&!loaded) && graphic_data->ReferenceCount==3;
    if (read_mask&&missing) {
        ::operator delete(currentFrame().data);
        currentFrame().data=0;
    }
    return ok;
}
struct TextLifecycle : CBaseClassNonCopyable { CWideString text; };
struct TextFixture {
    template<class T> static void require(T fn) { if (!fn) ++faults; }
    static bool prepare() {
        TextLifecycle object;
        if (object.text.PStringData) return false;
        require(&CEngineSubPrimitiveBase::operator delete);
        require(&CResource::ListInsert);
        require(&CResource::ListRemove);
        require(&CGraphicInfoFrame::InternalGetFrameForcedLoading);
        require(&CGraphicFrameData::Uninitialise);
        require(&FrameData::BeginLoading);
        require(&CEnginePrimitiveRenderer2D::Layer2DToSortDistance);
        void (CEngineSubPrimitiveRenderer::*submit)(ESubPrimitiveType,CEngineSubPrimitiveBase*,float,CEnginePrimitiveManager*)=&CEngineSubPrimitiveRenderer::AddSubPrimitive;
        require(submit);
        require(&CEngineSubPrimitiveBase::operator new);
        expected_frame=frame_store.reset();
        FrameData* frame=new FrameData(expected_frame);
        ::operator delete(frame);
        subprim=sub_store.reset();
        original=original_store.reset();
        CEngineSubPrimitiveText* record=new CEngineSubPrimitiveText(original);
        record->Text=original->Text;
        return !faults && allocations==1 && assignments==1 && constructs==1;
    }
};
int main()
{
    if(!TextFixture::prepare()) return 2;
    unsigned cases=0;
    for (int state=0;state<8;++state)
        for (unsigned mode=0;mode<32;++mode)
            for (int enable=0;enable<2;++enable)
                for (unsigned a=0;a<4;++a) {
                    const unsigned char alpha[]={0,1,127,255};
                    if (!run(state,mode,enable!=0,alpha[a])) {
                        printf("failure state=%d mode=%u enable=%d alpha=%u faults=%d alloc=%d assign=%d sort=%d add=%d ctor=%d load=%d force=%d\n",
                            state,mode,enable,a,faults,allocations,assignments,sorts,adds,constructs,loads,forces);
                        return 1;
                    }
                    ++cases;
                }
    printf("%u cases\n00bc7660_TEST PASS\n",cases);
    return 0;
}

// Constructing the missing frame installs the resource vtable. No virtual
// resource operation belongs to Render2DPrimitive on this path.
inline CResource::CResource() {}
inline CResource::~CResource() {}
inline CManagedTextureOwner::~CManagedTextureOwner() {}
inline CGraphicInfoFrame::CFrameData::~CFrameData() {}
inline void CIVCountedPointeeBase::Delete() const { ++faults; }
inline bool CResource::UnloadResource() { ++faults; return false; }
inline bool CResource::CanAbortResourceLoad(long) const { ++faults; return false; }
inline void CResource::OnResourceLoadAborted() { ++faults; }
inline void CResource::ResetDebugMemoryInUse() { ++faults; }
inline unsigned long CResource::GetDebugMemoryInUse() const { ++faults; return 0; }
inline void CResource::OnResourceLoaded() { ++faults; }
inline bool CResource::IsResourceLoaded() const { ++faults; return false; }
inline unsigned long CResource::GetUnloadableMemory() const { ++faults; return 0; }
inline void FrameData::ReleaseTexture() { ++faults; }
inline void FrameData::ResetDebugMemoryInUse() { ++faults; }
inline unsigned long FrameData::GetDebugMemoryInUse() const { ++faults; return 0; }
inline void FrameData::OnResourceLoaded() { ++faults; }
inline bool FrameData::IsResourceLoaded() const { ++faults; return false; }
inline unsigned long FrameData::GetUnloadableMemory() const { ++faults; return 0; }
