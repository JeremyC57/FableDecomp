// NInventory::CTCInventoryBase::CTCInventoryBase(CThing&) -- inventory component constructor: empty containers, selection states off, cleared def / bank pointers and animation angles, then loads the main graphics bank
// Leaf: ??0CTCInventoryBase@NInventory@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFF07, 409 bytes, `ret 4`; built for size with a frame pointer.
// Table: this unit writes 0x01253DBC (86 slots), compared with Fable.exe slot by slot.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, CGraphicDataBankInit() 0x00415B80, the CDisplayManager format queries 0x009BE830 / 870 / 8B0 / 6C0 / 610 / 590,
//   GFGetSystemManager 0x009A4EC0, CGraphicBankManager::OpenGraphicBank 0x009F83D0, CCountedPointer<CGraphicDataBank>::ReleaseData 0x00419108,
//   CTCBase::AddToGlobalTCs 0x00686ED0.
// Data: GPDisplayManager 0x013B8390 (Ego_r.pdb ?GPDisplayManager@@3PAVCDisplayManager@@A), BANK_HANDLE 0x013B8BA4 ("GBANK_MAIN").
// Class: engine/NInventory_CTCInventoryBase.h with the switches of the destructor 0x005C00A0. ESelectionState value 1 is SELECTION_STATE_OFF in that header.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CGRAPHICDATABANKINIT_CTOR_DECL_ONLY
#define FABLE_RETAIL_CGRAPHICBANKMANAGER_OPENGRAPHICBANK
#define FABLE_RETAIL_CDISPLAYMANAGER_ALLTEXTUREFORMATS
#define FABLE_RETAIL_ENGINE_LOADSCENE_PASS30
#include "fable_string.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CGraphicDataBankInit.h"
#include "engine/CDisplayManager.h"
#include "engine/CGraphicBankManager.h"
#include "engine/CSystemManager.h"

namespace { extern CCharString BANK_HANDLE; }      // 0x013B8BA4 "GBANK_MAIN"
extern CDisplayManager* GPDisplayManager;          // 0x013B8390

namespace std {
template<> vector<NInventory::CItem>::~vector();
template<> vector<NInventory::CCategory>::~vector();
}

namespace NInventory {

CTCInventoryBase::CTCInventoryBase(CThing& thing)
    : CTCBase(thing),
      InventoryOpen(false),
      OldIntervalDescInitialised(false),
      MenuArrowHighlightsCategoryUp(SELECTION_STATE_OFF),
      MenuArrowHighlightsCategoryDn(SELECTION_STATE_OFF),
      MenuArrowHighlightsItemUp(SELECTION_STATE_OFF),
      MenuArrowHighlightsItemDn(SELECTION_STATE_OFF),
      TriggerStateLeft(SELECTION_STATE_OFF),
      TriggerStateRight(SELECTION_STATE_OFF),
      GraphicManager(0),
      Dying(false),
      CategoryMoving(false),
      CategoryMovement(1.0f),
      CategoryMovementDirection(0.0f),
      InventoryAnimCurrentXRotationAngle(0.0f),
      InventoryAnimLastXRotationAngle(0.0f),
      InventoryAnimCurrentYRotationAngle(0.0f),
      InventoryAnimLastYRotationAngle(0.0f),
      InventoryAnimCurrentZRotationAngle(0.0f),
      InventoryAnimLastZRotationAngle(0.0f),
      RHSetInvItemDefIndex(0),
      ParentMapNumber(0)
{
    CGraphicDataBankInit params;
    GPDisplayManager->GetBestCompressedOpaqueTextureFormat(0x10, params.NonAlphaFormat);
    GPDisplayManager->GetBestCompressedAlphaTextureFormat(0x10, params.AlphaFormat);
    GPDisplayManager->GetBestCompressedBooleanAlphaTextureFormat(0x10, params.BooleanAlphaFormat);
    GPDisplayManager->GetBestAlphaTextureFormat(0x20, params.UncompressedAlphaFormat);
    GPDisplayManager->GetBestOpaqueTextureFormat(0x20, params.UncompressedNonAlphaFormat, false);
    GPDisplayManager->GetBestSignedTextureFormat(0x10, params.SignedFormat);
    params.MaxGraphicWidth = (unsigned long)-1;
    params.MaxGraphicHeight = (unsigned long)-1;
    params.GenerateMipmaps = false;
    params.AllowDither = false;
    CGraphicBankManager* manager = GFGetSystemManager()->GetGraphicBankManager();
    GraphicManager = manager->OpenGraphicBank(BANK_HANDLE, params, true, true).Data;
    AddToGlobalTCs();
}

}