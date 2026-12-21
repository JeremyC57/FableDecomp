// public: void __thiscall std::vector<class NGraphicAppearance::CPrimitive *, class std::allocator<class NGraphicAppearance::CPrimitive *>>::resize(unsigned int, class NGraphicAppearance::CPrimitive *co
// Leaf: ?resize@?$vector@PAVCPrimitive@NGraphicAppearance@@V?$allocator@PAVCPrimitive@NGraphicAppearance@@@std@@@std@@QAEXIABQAVCPrimitive@NGraphicAppearance@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006426A0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x006414A0 (CTCLight::DrawLight) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Resize_CRetailVector_006426a0@CRetailVector_006426a0@@QAEXKABJ@Z.
// Model: the caller 0x006414A0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_PAREN
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_LIGHTINGCHANNEL
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVELIGHT_INLINE
#define FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
#define FABLE_RETAIL_CRGBFLOATCOLOUR_SCALE
#define FABLE_RETAIL_CRGBFLOATCOLOUR_TO_CRGBCOLOUR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CWORLD_PEEKENVIRONMENT
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_GETTIME
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_CENVIRONMENT_SUNLIGHTATTENUATOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CRGBFloatColour.h"
#include "engine/CThing.h"
#include "engine/CTCLight.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CGraphicAppearanceDrawInfo.h"
#include "engine/NGraphicAppearance_CPrimitive.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitiveLight.h"
#include "engine/CEnvironment.h"
#include "engine/CGameTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CTCPhysicsBase.h"
extern long g_LightsDrawnThisFrame;
template void std::vector<NGraphicAppearance::CPrimitive *, std::allocator<NGraphicAppearance::CPrimitive *> >::resize(unsigned int, NGraphicAppearance::CPrimitive *const &);
