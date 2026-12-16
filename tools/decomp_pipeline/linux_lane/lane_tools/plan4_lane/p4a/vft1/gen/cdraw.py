import sys, os
W = sys.argv[1]
V = "AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@"
rows = [  # addr, class, vftable, slot0 addr, egor ctor addr, fablewin ctor addr, egor ClearPIN, fw ClearPIN, slot0 landed?
 ("0064d2e1", "CDrawRenown", "0125A550", "0064427C", "00690b30", "020e2e2b", "00687234", "020e3029", None),
 ("0064d2fd", "CDrawMorality", "0125A55C", "00644295", "00690b4c", "020e309d", "0068733c", "020e3389", None),
 ("0064d319", "CDrawCrime", "0125A568", "0064431B", "00690b68", "020e3bbc", "006873c5", "020e3cb4", "landed"),
 ("0064d36d", "CDrawAutoPickups", "0125A58C", "0064440B", "00690bf5", "020e5786", "006874bb", "020e5852", "landed"),
]
for a, c, vt, s0, er, fw, ec, fc, landed in rows:
    A = a.upper()
    leaf = f"??0{c}@NPlayerGui@@QAE@AAVCPlayerGui@@{V}@Z"
    s0note = ("the landed row " + s0 + " binds it") if landed else ("unlanded; the slot name is the PDB spelling, vtgate2's PDB-name path")
    src = f"""#pragma optimize("s",on)
// NPlayerGui::{c}::{c}(CPlayerGui&, std::vector<CDrawBase*>&) -- forwards both references to CDrawBase, then this class's vtable
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{A}, 28 bytes; size-mode TU as before (the row's pragma is HEAD's).
// Retail bytes:  push esi ; push [esp+0Ch] ; mov esi,ecx ; push [esp+0Ch] ; call CDrawBase::CDrawBase ; mov dword ptr [esi],offset {c}::`vftable' ; mov eax,esi ; pop esi ; ret 8
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is {leaf.split('@@QAE')[0]}@@... in Ego_r.pdb (0x{er}) and FableWin.pdb
//   (0x{fw}) publics, and the table already binds that spelling here (witness 0x0043B570 CPlayerGui::CPlayerGui). The class scope is
//   NPlayerGui::{c} in both PDBs' type records (Ego_r / FableWin TPI unique name V{c}@NPlayerGui@@) and in retail RTTI
//   .?AV{c}@NPlayerGui@@ (vftable 0x{vt}), so the vftable is ??_7{c}@NPlayerGui@@6B@ (was ??_7{c}@@6B@).
// Vftable slots (rtti-vtables-full.tsv): slot 0 = 0x{s0}, this class's ?ClearPrimitivesIfNecessary@{c}@NPlayerGui@@UAEXXZ (Ego_r 0x{ec},
//   FableWin 0x{fc}; {s0note}); slot 1 = 0x00442760, CDrawBase::ClearPrimitives (engine/NPlayerGui_CDrawBase.h VSLOTS order).
// Base constructor: ??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@{V}@Z 0x0064CC65 (Ego_r / FableWin; table witness 0x0064E1BE).
// Was a local model (struct CDrawBase / {c} with a placeholder v00, CPlayerGui* / void* arguments) emitting ??0{c}@@QAE@PAVCPlayerGui@@PAX@Z.
// Row-local model of {c}: no engine header declares the class (NF533-1; engine/CPlayerGui.h forward-declares it only).
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
namespace NPlayerGui {{
class {c} : public CDrawBase {{
public:
    {c}(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
    virtual void ClearPrimitivesIfNecessary();   // slot 0, 0x{s0}
}};
{c}::{c}(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(playerGui, illustrators)
{{
}}
}}
"""
    test = f"""// Behaviour test for 0x{A} NPlayerGui::{c}::{c} (P4A_VFT1): links the row object. CDrawBase's constructor, its two virtuals and
// this class's ClearPrimitivesIfNecessary are defined here; the object is built in static storage (no destructor runs). Checks: both
// references reach CDrawBase's constructor by address, the vptr is the class's own (not CDrawBase's), and slot 0 / slot 1 call
// {c}::ClearPrimitivesIfNecessary / CDrawBase::ClearPrimitives.
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
#include <stdio.h>
#include <new>
namespace NPlayerGui {{
class {c} : public CDrawBase {{
public:
    {c}(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
    virtual void ClearPrimitivesIfNecessary();
}};
}}
static const void* g_gui = 0; static const void* g_ill = 0; static int g_slot = 0; static const void* g_baseVptr = 0;
NPlayerGui::CDrawBase::CDrawBase(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
{{
    g_gui = &playerGui; g_ill = &illustrators; g_baseVptr = *(const void* const*)this;
}}
void NPlayerGui::CDrawBase::ClearPrimitivesIfNecessary() {{ g_slot = 1; }}
void NPlayerGui::CDrawBase::ClearPrimitives() {{ g_slot = 2; }}
void NPlayerGui::{c}::ClearPrimitivesIfNecessary() {{ g_slot = 3; }}
static __declspec(noinline) NPlayerGui::CDrawBase* AsBase(void* p) {{ return (NPlayerGui::CDrawBase*)(NPlayerGui::{c}*)p; }}
static double g_obj[(sizeof(NPlayerGui::{c}) + 7) / 8];
static char g_guiStore[16]; static double g_illStore[4];
int main(void)
{{
    CPlayerGui& gui = *(CPlayerGui*)g_guiStore;
    std::vector<NPlayerGui::CDrawBase*>& ill = *(std::vector<NPlayerGui::CDrawBase*>*)g_illStore;
    NPlayerGui::{c}* p = new (g_obj) NPlayerGui::{c}(gui, ill);
    int ok = ((void*)p == (void*)g_obj) && g_gui == (const void*)g_guiStore && g_ill == (const void*)g_illStore;
    ok = ok && *(const void* const*)g_obj != g_baseVptr;
    NPlayerGui::CDrawBase* b = AsBase(g_obj);
    b->ClearPrimitivesIfNecessary(); ok = ok && g_slot == 3;
    b->ClearPrimitives(); ok = ok && g_slot == 2;
    if (ok) {{ printf("{a}_TEST PASS\\n"); return 0; }}
    printf("{a}_TEST FAIL\\n");
    return 1;
}}
"""
    d = f"{a[:2]}/{a[2:4]}"
    open(f"{W}/rebuild/src/compiled/{d}/{c}_{c}_{a}.cpp", "w", newline="\n").write(src)
    open(f"{W}/rebuild/tests/{d}/{c}_{c}_{a}_test.cpp", "w", newline="\n").write(test)
    print("wrote", a, c)
