// Retail opt-in (Codex 2026-11-10): complete original types from both PDBs and native field/virtual offsets; see 00b396e0 NAMING_EVIDENCE.md.
#ifndef FABLE_ENGINE_CENGINEPRIMITIVE_H
#define FABLE_ENGINE_CENGINEPRIMITIVE_H
// Ego_r.pdb CEnginePrimitive, sizeof 0xC (row 0x0074BC20): Type +0, InterpolationSet +4, ThemeChannelDesc +8; not polymorphic. Base of every CEnginePrimitive<Kind>
// that CIEngine::AddPrimitive / SetPersistentPrimitive take. The constructor is inline (CEnginePrimitiveLine / CEnginePrimitiveText 0x004C3090 / 0x004C3120 store its
// fields in place); FableWin.pdb has it public. The enumerators of the two enums are in no name set on disk: forward-declared, as engine/CEnginePrimitiveManager.h does.
#include "rebuild_abi.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
enum EEnginePrimitiveType;
enum EEngineInterpolationSet;
class CEnginePrimitive {
#ifdef FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
public:
    // Retail opt-in (Codex pass20): exact original public3-argument ctor; id is unused.
    CEnginePrimitive(EEnginePrimitiveType type,unsigned __int64,EEngineInterpolationSet interpolation_set)
        :Type(type),InterpolationSet(interpolation_set){}
#else
protected:
#if defined(FABLE_RETAIL_STEALTH_DRAW) || defined(FABLE_RETAIL_CTEXT_DRAW_PRIMITIVE_BODIES)
public:
    CEnginePrimitive(EEnginePrimitiveType type,unsigned __int64 id,EEngineInterpolationSet interpolation_set):Type(type),InterpolationSet(interpolation_set){}
protected:
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVE_PUBLIC_CTOR   // FableWin.pdb: ??0CEnginePrimitive@@QAE, public
public:
#endif
    CEnginePrimitive(EEnginePrimitiveType type, EEngineInterpolationSet interpolation_set)
        : Type(type), InterpolationSet(interpolation_set) { }
#endif
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
    EEnginePrimitiveType GetType()const{return Type;}
#endif
    EEnginePrimitiveType             Type;                 // +0x00
    EEngineInterpolationSet          InterpolationSet;     // +0x04
    CEnginePrimitiveThemeChannelDesc ThemeChannelDesc;     // +0x08
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitive) == 0xC);
#endif
