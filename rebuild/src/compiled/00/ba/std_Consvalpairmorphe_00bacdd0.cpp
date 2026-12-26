// CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags) -- hands the primitive to the first scene of the manager's list
// Leaf: ?AddPrimitive@CEnginePrimitiveManager@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BACDD0, 12 bytes: `mov eax,[ecx+4] ; mov ecx,[eax] ; mov ecx,[ecx] ; jmp CEngineScene::AddPrimitive 0x00B94D30`.
// Name: Ego_r.pdb and FableWin.pdb. Six landed rows call the address by it, on a CEnginePrimitiveManager and with these two arguments.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CENGINESCENE_ADDPRIMITIVE
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEngineScene.h"

void CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags)
{
    SceneList[0]->AddPrimitive(primitive, flags);
}
