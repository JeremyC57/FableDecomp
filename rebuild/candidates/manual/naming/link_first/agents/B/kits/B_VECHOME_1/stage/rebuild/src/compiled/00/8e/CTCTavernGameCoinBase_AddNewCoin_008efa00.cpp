// CTCTavernGameCoinBase::AddNewCoin(const C3DVector& position) -- add an owned coin (radius and density from the coin def, a new game piece), hold it at the board position and place its mesh
// Leaf: ?AddNewCoin@CTCTavernGameCoinBase@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EFA00, 250 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb ?AddNewCoin@CTCTavernGameCoinBase@@QAEXABVC3DVector@@@Z; the callers 0x007CF7E0, 0x007D00F0 and 0x007D2EF0 use it.
// Callees: CDefClassBase::GetSubDef<CTavernGameCoinBaseDef> 0x008F00F0, CTCTavernGame::CreateGamePiece 0x005EA9B0, Coin's constructors
//   0x008EF200 and 0x008EFF40, vector<Coin>::_M_insert_overflow 0x008F0450, the thing pointer's destructor 0x00A01C10 and GetPItem
//   0x00A01B50, CTCTavernGame::PositionMesh 0x005EABC0 (static, __fastcall).
// Shape: only X and Y of the position are read, so it is taken as a C2DVector (a three-float copy is 6 bytes longer). The coin is a
//   temporary in push_back; the thing pointer is reached through a reference, so its address is formed before the arguments.
// Text: the shared CTCTavernGameCoinBase, Coin and def headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_COIN_UPDATE_PASS27
#define FABLE_RETAIL_CTAVERNGAMECOINBASEDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_MASS_INLINE_DTOR_PASS26
#define FABLE_RETAIL_COIN_OWNER_TYPE_PASS26
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameCoinBaseDef.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"

void CTCTavernGameCoinBase::AddNewCoin(const C3DVector& position)
{
    CDefPointer<const CTavernGameCoinBaseDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    Coins.push_back(Coin(def->CoinRadius, def->CoinIDensity, (CThing*)CreateGamePiece(def->CoinDefIndex), true));
    Held = Coins.end() - 1;
    Held->Pos = *(const C2DVector*)&position;
    CIntelligentPointer<CThing>& thing = Held->Thing;
    PositionMesh((CThing*)thing.GetPItem(), BoardPos, BoardRHSet, C3DVector(Held->Pos.X, Held->Pos.Y, 0.0f), 0.0f, 0.0f);
}
