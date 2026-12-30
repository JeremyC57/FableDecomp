// CTCInventoryBase::GetMiniMapGraphic(const CRegion* region) -- the mini-map graphic index for `region` from the GUI def's graphic table (0 when the region's graphic is not in the table); when it is the prison courtyard and the living hero stands above the courtyard's upper floor height, the second courtyard graphic is returned instead
// Leaf: ?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z
// Naming (agentNF31, 2026-11-12): signature respelled (const CRegion*) non-const returning long -> const member taking CRegion&
//   returning unsigned long: Ego_r.pdb 0x00620EC7 + FableWin.pdb 0x01823160 / 0x0236E25F
//   ?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z; the landed caller 0x005FBAA0 binds this symbol.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BEB57, length 233 bytes (`ret 4`). Frame-pointer size TU: optimize("s", on).
// Callees: PeekGuiDef @ 0x00438570 (`__fastcall`; MiniMapGraphics -- map<CCharString,long> -- at retail +0x94C), map::find
// @ 0x0042B467 (STLport node: key +0x10, value +0x14; end() is the header at +0), CCharString(const char*, long) @ 0x0099EBF0 and
// ~CCharString @ 0x0099EAE0 ("MINIMAP_PRISONCOURTYARD1" 0x01253D5C, "MINIMAP_EXECUTIONTREE" 0x01253D44, "MINIMAP_PRISONCOURTYARD2"
// 0x01253D24), CTCBase::GetPlayerManager() const @ 0x00686D50, CPlayerManager::GetMainPlayer() const @ 0x00449960,
// CPlayer::PeekPControlledCreature @ 0x00487DD0, IS_THING_ALIVE<T> @ 0x0043DBF0 (`__fastcall`, the pointer by reference), CThing::
// GetPos @ 0x004C73D0; the float 0x01253D40 (51.0) is the landed g_mapEdgeZ. CRegion::MiniMapGraphic at retail +0x28.
// Shape: the landed CMiniMapDisplay::InitialiseOnRegionLoad idiom -- each lookup key is a block-scoped CCharString local whose
// find result is read after the block (`mov esi,eax ; dtor ; mov edi,[esi+14h]`); the first and third keys and the hero pointer share
// the dead argument slot ([ebp+8]) because their scopes are disjoint (the hero lives in its own block), the "MINIMAP_EXECUTIONTREE"
// key sits in [ebp-8]: its block builds and destroys the name without a lookup, a leftover of the execution-tree special case that
// this function no longer has. The GUI def is a pointer local so the table address is one `lea esi,[eax+94Ch]`; `this` is spilled
// to [ebp-0Ch]. The height test is `Z > 51.0f` (`fcomp ; test ah,41h ; jne` skips on below-or-equal).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_CLOTHING_TREE_ITERATOR_SPEED_PASS33
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_MINIMAPGRAPHIC
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerGui.h"
#include "engine/CRegion.h"
#include "engine/C3DVector.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/ThingAlive.h"
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
extern const float g_mapEdgeZ;                  // 0x01253D40 (51.0f)
#include "engine/NInventory_CTCInventoryBase.h"

typedef std::map<CCharString, long> CGraphicMap;

namespace NInventory {
unsigned long CTCInventoryBase::GetMiniMapGraphic(CRegion& region) const
{
    const CPlayerGuiDef* guiDef = &CPlayerGui::PeekGuiDef();
    long graphic = 0;
    bool isPrisonCourtyard = false;
    CGraphicMap::const_iterator found = guiDef->MiniMapGraphics.find(region.GetMiniMapGraphic());
    if (found != guiDef->MiniMapGraphics.end()) {
        graphic = found->second;
        CGraphicMap::const_iterator courtyard;
        {
            CCharString name("MINIMAP_PRISONCOURTYARD1");
            courtyard = guiDef->MiniMapGraphics.find(name);
        }
        {
            CCharString name("MINIMAP_EXECUTIONTREE");
        }
        if (graphic == courtyard->second)
            isPrisonCourtyard = true;
    }
    {
        const CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
        if (IS_THING_ALIVE(hero) && isPrisonCourtyard && hero->GetPos().Z > g_mapEdgeZ) {
            CGraphicMap::const_iterator upperCourtyard;
            {
                CCharString name("MINIMAP_PRISONCOURTYARD2");
                upperCourtyard = guiDef->MiniMapGraphics.find(name);
            }
            graphic = upperCourtyard->second;
        }
    }
    return graphic;
}
}