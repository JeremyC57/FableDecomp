// CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& other) -- copy constructor: CBaseObject copy, own vtable, add-ref copy of the PImp counted pointer
// Leaf: ??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00905330, length 45 bytes.
// Callees: CBaseObject::CBaseObject(const CBaseObject&) @ 0x0099A390 (stores the CBaseObject vtable
// 0x0129A7D8 and clears the intelligent-pointer link at +4: a copied object starts unlinked).
// Vtable: 0x0127094C (CScriptGameResourceObjectScriptedThingBase, rtti-vtables.tsv).
// Shape: `other` loaded into edi and pushed for the base copy constructor; the derived vtable store
// follows the base call, then the counted pointer at +8 {Data, Info} is copied by its own inline copy
// constructor (a member object, so it is scheduled after the vtable store) and the shared count block
// is add-ref'd in place (`test eax,eax ; mov [esi+0Ch],eax ; je ; inc dword ptr [eax]`).
// Class: engine/CScriptGameResourceObjectScriptedThingBase.h (PImp +8, size 0x10).
// Option S thin row (owner ruling 2026-11-24): the implicit copy constructor, which Ego_r.pdb has in script_resource_object_scripted_thing.obj. The landed unit
//   0x00903810 of that file (CScriptGameResourceObjectScriptedThing::CreateNullHandle) emits it and the deleting destructor 0x007E7520 as pick-any COMDATs whose
//   bytes and relocations equal retail's; it is included below with no code of its own, and compiled with that unit's catalog flags.
//   The row's own class model, which left the destructor out, is gone with it.
#include "../src/compiled/00/90/CScriptGameResourceObjectScriptedThing_CreateNullHandle_00903810.cpp"
