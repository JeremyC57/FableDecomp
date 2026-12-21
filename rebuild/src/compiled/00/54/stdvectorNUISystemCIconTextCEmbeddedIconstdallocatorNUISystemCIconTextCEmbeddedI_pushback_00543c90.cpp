// public: void __thiscall std::vector<struct NUISystem::CIconText::CEmbeddedIcon, class std::allocator<struct NUISystem::CIconText::CEmbeddedIcon>>::push_back(struct NUISystem::CIconText::CEmbeddedIcon 
// Leaf: ?push_back@?$vector@UCEmbeddedIcon@CIconText@NUISystem@@V?$allocator@UCEmbeddedIcon@CIconText@NUISystem@@@std@@@std@@QAEXABUCEmbeddedIcon@CIconText@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00543C90; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00542780 (NUISystem::CIconText::AddIcon) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?PushBack_SRecord28_00543c90@CRetailVector_SRecord28@@QAEXABUSRecord28@@@Z.
// Model: the caller 0x00542780's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CICONTEXT_VSLOTS
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CICONTEXT_EMBEDDEDICON_ARGS_CTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CTEXTURE
#include "fable_string.h"
#include "engine/NUISystem_CIconText.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicInfo.h"
template void std::vector<NUISystem::CIconText::CEmbeddedIcon, std::allocator<NUISystem::CIconText::CEmbeddedIcon> >::push_back(NUISystem::CIconText::CEmbeddedIcon const &);
