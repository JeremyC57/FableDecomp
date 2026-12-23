#ifndef FABLE_ENGINE_FABLE_SLOT_TYPES_H
#define FABLE_ENGINE_FABLE_SLOT_TYPES_H
// The types that the declarations in engine/CScriptThingSlots.h and engine/CScriptGameResourceObjectScriptedThingBaseSlots.h name, declared only:
// fewer names than engine/fable_nscript_forward.h, because the rows that use the slot lists have models of their own (a CCountedPointer without a
// template, for one). Class keys as in the PDBs' names. Enums: VC7.1 accepts the declaration before or after the row's own definition.
class C3DVector;
class CCharString;
class CThing;
class CScriptThing;
class CScriptGameResourceObjectScriptedThingBase;
namespace std {
template <class T> class allocator;
template <class T, class A> class vector;
}
#if defined(_MSC_VER)
enum EAIStateGroupType;
enum EScriptAIPriority;
enum EHeroAbility;
enum EScriptEntityMoveType;
enum ETextGroupSelectionMethod;
#endif

#endif // FABLE_ENGINE_FABLE_SLOT_TYPES_H
