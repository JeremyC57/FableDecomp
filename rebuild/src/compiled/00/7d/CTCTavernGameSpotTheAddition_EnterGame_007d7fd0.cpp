// CTCTavernGameSpotTheAddition::EnterGame() -- tavern-game EnterGame, camera onto the def's camera point, timer reset, then the pointer piece is created from the game def and placed at the game position raised by the pointer height
// Leaf: ?EnterGame@CTCTavernGameSpotTheAddition@@UAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D7FD0, 234 bytes (plain `ret`); CTCTavernGameSpotTheAddition vtable
// 0x0126F814 slot 29. Ego_r.pdb `?EnterGame@CTCTavernGameSpotTheAddition@@UAEXXZ`.
// Callees: CTCTavernGame::EnterGame() 0x005EC0F0 (non-virtual base call); CTCTavernGame::GetDef(CDefPointer*)
//          0x005EA000 (Ego_r.pdb GetDef, out of line in this TU); CDefStringTable::GetString(long) 0x009D49B0 on
//          GDefStringTable 0x013CA828; CTCTavernGame::CameraUseCameraPoint(const CCharString&) 0x005EBFA0;
//          ~CCharString 0x0099EAE0; CDefClassBase::GetSubDef<CTavernGameSpotTheAdditionDef> 0x007D9A80 (the inline
//          GetDef of this class); CTCTavernGame::CreateGamePiece(long) 0x005EA9B0; CTCTavernGame::PositionMesh(CThing*,
//          const C3DVector&, const CRightHandedSet&, const C3DVector&, float, float) 0x005EABC0 (static `__fastcall`);
//          both defs' slot 1 on release.
// Layout: retail CTCTavernGameSpotTheAddition (Ego_r.pdb - 0x1c from FirstRound on): CurrentTime +0xf4, Pointer +0x104,
//         FirstRound +0x14c, GamePositionRHSet +0x14d and GamePositionPos +0x165 (unaligned in the PDB too: the vector
//         classes are `#pragma pack(1)`); CTavernGameDef::CameraName +0x90; CTavernGameSpotTheAdditionDef PointerModel
//         +0x64, PointerHeightOffset +0x68 (Ego_r.pdb - 8 after its two vectors).
// Shape: the camera name is a named CCharString in its own block, sharing its frame word with the class def pointer
//        declared after it; the class def stays in edi to the short `dec [edi+4] ; jne` release only when VC7.1 sees
//        the GetSubDef body (stand-in above under `#pragma auto_inline(off)`, as PositionCover 0x007D7F10); the game def
//        released last through its inline null-tested ReleaseTemporary(); the offset is a C3DVector temporary
//        (0, 0, height) built after the two trailing float pushes. Only EnterGame is graded.
// PositionMesh (sweep3, FINDINGS chunk 481 "PositionMesh's 5th parameter is float"): Ego_r/FableWin
//   ?PositionMesh@CTCTavernGame@@SIXPAVCThing@@ABVC3DVector@@ABVCRightHandedSet@@1MM@Z -- a static __fastcall member taking
//   (CThing*, const C3DVector&, const CRightHandedSet&, const C3DVector&, float, float); C3DVector, CRightHandedSet and CThing
//   are classes (V in every PDB signature).
// NF49 (round 7): the def classes come from the shared headers (were local CDefPointer<const CTavernGameDef> / CCharString / CDefStringTable / CRefCounted / CDefVirtual / CTavernGameDef / CTavernGameSpotTheAdditionDef / CSpotTheAdditionDefPointer / CDefinitionManager / CDefClassBase models and a same-TU
// stand-in GetSubDef body): the call at 0x007D9A80 is the member template
// ??$GetSubDef@VCTavernGameSpotTheAdditionDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameSpotTheAdditionDef@@@@@Z (Ego_r.pdb / FableWin.pdb), its body visible
// and kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, the 0x0066BC10 idiom).
// Account C (2026-12-27): the local CThing, CRightHandedSet, CTCTavernGame and CTCTavernGameSpotTheAddition are gone; the classes come from engine/CTCTavernGame.h and
//   engine/CTCTavernGameSpotTheAddition.h. The base call has the PDB name ?EnterGame@CTCTavernGame@@UAEXXZ (virtual, slot 29).
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTCTAVERNGAME_CAMERAPOINT
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#include "stlport/fable_containers.h"
#include "fable_game.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameSpotTheAdditionDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingObject.h"
#include "engine/CTCTavernGameSpotTheAddition.h"

void CTCTavernGameSpotTheAddition::EnterGame()
{
    CTCTavernGame::EnterGame();
    CDefPointer<const CTavernGameDef> gameDef;
    GetDef(&gameDef);
    {
        CCharString camera = gameDef->CameraName.GetString()   /* NF49: CDefString::GetString, GDefStringTable.GetString(TablePos) in place */;
        CameraUseCameraPoint(camera);
    }
    CDefPointer<const CTavernGameSpotTheAdditionDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    CurrentTime = 0;
    Pointer = CreateGamePiece(def->PointerModel);
    PositionMesh(Pointer, GamePositionPos, GamePositionRHSet, C3DVector(0.0f, 0.0f, def->PointerHeightOffset), 0.0f, 0.0f);
}