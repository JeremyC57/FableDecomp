// CTCObjectAugmentations::GetStaminaToAddThisFrame() const -- sum, over the attached augmentations whose stamina frequency is positive, the def's stamina increase on every frame that is a multiple of the frequency in frames (frequency * frames-per-second, rounded)
// Leaf: ?GetStaminaToAddThisFrame@CTCObjectAugmentations@@QBEJXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00766330, 199 bytes (plain `ret`; PDB ?GetStaminaToAddThisFrame@CTCObjectAugmentations@@QBEJXZ).
//   The catalog labels this body "GetHealthToAddThisFrame" (twin of 0x00766260): it reads the stamina fields +0x44/+0x48.
// Callees: CDefClassBase::GetSubDef<CAugmentationDef> @ 0x0042B248 (landed), CWorld::GetWorldFrame() @ 0x0049D870 (static), the def
//   release through vtable slot 1 (`dec [esi+4] ; jne`). Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550, DELTA_NOTIONAL_ZERO @ 0x0129BA3C.
// Layout: Ego_r.pdb CTCObjectAugmentations Augmentations +0x14 (vector<CDefPointer<CThingBaseDef>>, 12-byte retail vector);
//   CAugmentationDef (PDB = retail) frequency/increase +0x44/+0x48.
// Retail-asm: 0x0076639A..0x007663B4 `fld [ebp-8] ; fadd [ebp-14h] ; fistp dword ptr [ebp-0Ch] ; fild [ebp-0Ch] ; fsub [ebp-10h] ; fstp [ebp-18h] ; mov eax,[ebp-8] ; cmp eax,[ebp-18h] ; jne ; dec dword ptr [ebp-0Ch]` -- the engine's inline-assembly ceiling helper expanded in place (0.5f / 1.0f stored as frame constants, a bare dword fistp into a named long, the bit compare and `jne ; dec dword ptr` in the same 10-instruction block: rasm1 family (b)). VC7.1 emits no bare dword fistp from C++ (`(long)x` calls __ftol2, /QIfist gives `fistp qword`, /arch:SSE2 cvttss2si: rasm1 probe family (a)); the result is read back by C++ after the block.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Model: the shared engine headers with their opt-ins; the shared GetSubDef<CAugmentationDef> body is visible, as retail's template is.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CAUGMENTATIONDEF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_MEMBERS
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_QUERIES
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_DAMAGEMULTIPLIER
#define FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAugmentationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/GFFloatToLongCeil.h"

extern const float DELTA_NOTIONAL_ZERO;
#pragma optimize("y", off)

long CTCObjectAugmentations::GetStaminaToAddThisFrame() const
{
    long total = 0;
    for (unsigned long i = 0; i < Augmentations.size(); ++i) {
        if (Augmentations[i].Get()) {
            CDefPointer<const CAugmentationDef> augmentation;
            Augmentations[i]->GetSubDef(&augmentation);
            if (augmentation->FrequencyToAddStaminaInSeconds > DELTA_NOTIONAL_ZERO) {
                long period = GFFloatToLongCeil(CMainGameComponent::GetConstantFPS() * augmentation->FrequencyToAddStaminaInSeconds);
                if (CWorld::GetFrame() % period == 0)
                    total += augmentation->StaminaToAddPerIncrease;
            }
        }
    }
    return total;
}
