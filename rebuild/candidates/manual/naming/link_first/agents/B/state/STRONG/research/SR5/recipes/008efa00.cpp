// Leaf: ?AddNewCoin@CTCTavernGameCoinBase@@QAEXABVC3DVector@@@Z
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
