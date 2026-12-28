// CIntelligentPointer_SizeOwner.inl: no include guard, one inclusion per pointee type.
//   #include "engine/CIntelligentPointer.h"
//   #define FABLE_SIZE_OWNER_POINTEE CThingObject
//   #include "engine/CIntelligentPointer_SizeOwner.inl"
// Fable.exe keeps, for some pointee types, the scalar deleting destructor (??_G, 30 bytes, `pop ecx` after operator delete, no alignment)
// that a translation unit compiled for size wrote; the copies of the units compiled for speed (28 bytes, `add esp,4`) lost at link time.
// VC7.1 makes a ??_G when a constructor needs the class table and gives it the optimize mode in force at the NEXT DECLARATION. This file makes
// the size copy for one pointee type and leaves every other function of the unit at the command-line mode (the per-type blocks at
// the end of CIntelligentPointer.h, TAVERN_TABLE_POINTER_OWNER_PASS33 and others, are the same text for one type each).
// Include it before the first use of the type and before any optimize pragma of the source (the restore is optimize("",on)).
// A pointee that `class X;` cannot name (a const type, a type in a namespace): declare the class first and also define
//   FABLE_SIZE_OWNER_POINTEE_DECLARED
// (homes 0x006548A5 NParticleEngine::CParticleEmitter, 0x0065E117 const CThingTrackNode).
// Fidelity: scaffolding, not retail (which object a pick-any copy came from is a link-order fact, not a source text).
#ifndef FABLE_SIZE_OWNER_POINTEE_DECLARED
class FABLE_SIZE_OWNER_POINTEE;
#endif
template<> inline CIntelligentPointer<FABLE_SIZE_OWNER_POINTEE>::~CIntelligentPointer() {}
template<> inline CIntelligentPointer<FABLE_SIZE_OWNER_POINTEE>::CIntelligentPointer();
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CIntelligentPointer<FABLE_SIZE_OWNER_POINTEE>::CIntelligentPointer() {}
#ifndef FABLE_SIZE_OWNER_POINTEE_DECLARED
class FABLE_SIZE_OWNER_POINTEE;   // the next declaration: without it the ??_G is still made for speed
#else
class CBaseObject;
#endif
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#undef FABLE_SIZE_OWNER_POINTEE
#undef FABLE_SIZE_OWNER_POINTEE_DECLARED
