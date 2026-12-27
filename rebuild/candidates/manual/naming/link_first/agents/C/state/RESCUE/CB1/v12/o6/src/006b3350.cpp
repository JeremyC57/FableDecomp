// CEnvironment::BuildThemes() -- the themes from the lighting table of the environment definition
// Leaf: ?BuildThemes@CEnvironment@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B3350, 165 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, private in the class records.
// Callees: CCharString::ToWideString 0x0099E480, CAFile::ConvertPathToFullPath 0x00999110, CEnvironmentLookupTexture::CEnvironmentLookupTexture 0x00885F50, CEnvironmentThemeResourcePallette::Build 0x00888A60.
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_CENVIRONMENTLOOKUPTEXTURE_LIFETIME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_ENVIRONMENTDEF
#define FABLE_RETAIL_CENVIRONMENTDEF_PARENT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30
#define FABLE_RETAIL_CIDRAWENVIRONMENT_BASE
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_IMPLICIT
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_CTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_CTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CTOR
#define FABLE_RETAIL_CENVIRONMENT_THEMESTACKS
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_UPDATE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_CENVIRONMENT_CTOR
#define FABLE_RETAIL_CENVIRONMENT_LIFETIME
#include "fable_string.h"
void operator delete[](void*) throw();   // 0x00BFEB1C, declared before the inline destructor that calls it
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentLookupTexture.h"
#include "engine/CEnvironment.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CEnvironmentDef.h"
class CAFile { public: static CWideString __fastcall ConvertPathToFullPath(const CWideString& path); };   // 0x00999110

void CEnvironment::BuildThemes()
{
    const CEnvironmentDef& def = DefinitionManager.PeekEnvironmentDef();
    CWideString path(L"data\\LightingTable\\");
    path += def.ColourLookupTexture.ToWideString();
    path = CAFile::ConvertPathToFullPath(path);
    NEnvironmentInternal::CEnvironmentLookupTexture texture(path);
    ThemeSet.Build(DefinitionManager, def, texture);
}
