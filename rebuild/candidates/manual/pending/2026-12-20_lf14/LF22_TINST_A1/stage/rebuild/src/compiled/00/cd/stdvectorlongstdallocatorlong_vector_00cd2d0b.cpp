// public: __thiscall std::vector<long, class std::allocator<long>>::~vector<long, class std::allocator<long>>(void)
// Leaf: ??1?$vector@JV?$allocator@J@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2D0B; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00CBFB7D (RunCutsceneMacro) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?ReleaseFirstMember_00cd2d0b@CFirstMemberOwner_00cd2d0b@@QAEXXZ.
// Model: the caller 0x00CBFB7D's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#pragma optimize("s", on)
#include <string.h>
#include <stdlib.h>
#include <math.h>
#define FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH_ASSERT
#define FABLE_RETAIL_CBASICSTRING_EQ_OUTOFLINE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CCHARSTRING_WHITESPACE
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_COUNT
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#include "fable_string.h"
#include "fable_assert.h"
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_CUTSCENE_STRING_CONTAINER_OWNERS
#define FABLE_RETAIL_CUTSCENE_SPEED_SET_ERASE_PASS30
#define FABLE_RETAIL_CUTSCENE_SPEED_SET_CLEAR_PASS30
#define FABLE_RETAIL_CUTSCENE_SPEED_SET_DTOR_PASS30
#define FABLE_RETAIL_CUTSCENE_SET_INSERT_PASS30
#define FABLE_RETAIL_CUTSCENE_SET_CONSTRUCTION_PASS30
#include "stlport/fable_map.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CTOR_FORCEINLINE
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#define FABLE_RETAIL_GSIBASE_ENDLETTERBOX_PUBLIC
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#include "engine/CDefinitionManager.h"
#include "engine/fable_script_cutscene.h"
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CASuspendableProcess.h"
#include "engine/CSuspendableProcessMicrothread.h"
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_CUTSCENE
#include "engine/CPlayerGui.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_text.h"
#include "engine/CRGBColour.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CScreenFilterSThingByPass.h"
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CCutsceneDef.h"                                                 
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> CCutsceneActorMap;
template<> std::vector<CScriptGameResourceObjectScriptedThingBase>::~vector();
CDefinitionManager* GFGetPDefinitionManager();
extern CGameScriptInterfaceBase* pDSTGame;
extern long g_CutsceneSoundFrame;
extern bool g_bSkipCutsceneWithActionButton;
extern bool GlobalCutsceneOverridingMusic;
extern CSuspendableProcessMicrothread* g_pScriptRunner;
static inline bool IsScriptingActor(const CScriptGameResourceObjectScriptedThingBase* actor)
{
    return actor && actor->IsValid();
}
CScriptThing __fastcall GetBestThingFromMarkerList(const std::vector<CScriptThing>&, const CScriptThing&, const CScriptThing&, bool);
void __fastcall InitializeMusicTypes();
void __fastcall PlayCutsceneSound(std::map<int, CCharString>&, int);
bool __fastcall CutsceneCameraPreloader(std::vector<CCharString>&, bool, long*);
float __fastcall GFCharStringToFloat(const CCharString&);
long __fastcall GFCharStringToInt(const CCharString&);
long __fastcall GFStringToInt(const char*);
float __fastcall GFStringToFloat(const char*);
double __fastcall GFGetTime();
extern CSymbolMap* AtmosMusicType;
namespace NGlobalConsole {
extern bool GDefaultToUsingPhysicsInCutsceneAnimations;
}
extern CWideString HACK_GameInfoString;
template <class T>
bool __fastcall IS_THING_ALIVE(const T& thing)
{
    if (!thing)
        return false;
    if (!thing->IsAlive())
        return false;
    return true;
}
#define CUTSCENE_FRAME()                                        \
    if (doScriptFrames)                                         \
        pDSTGame->NewScriptFrame();                             \
    PlayCutsceneSound(sounds, g_CutsceneSoundFrame);            \
    if (g_CutsceneSoundFrame != -1)                             \
        ++g_CutsceneSoundFrame
static inline float CSPositionY(const C3DVector& position) { return position.Y; }
template  std::vector<long, std::allocator<long> >::~vector<long, std::allocator<long> >();
