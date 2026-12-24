// CShaderLight::CShaderLight() -- base CBase() then this class's vtable
// Leaf: ??0CShaderLight@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B492C0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],offset CShaderLight::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2F0 runs, then the compiler stores this class's vtable (0x012A2108
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// This file is the unit of retail's engine_lighting.obj constructors (FableWin.pdb): 0x00B49320 and 0x00B49950 are rows on it. Both derived
// constructors expand this one; its table store is dead there.
#define FABLE_RETAIL_CSHADERLIGHT_CTOR
#include "engine/CShaderLight.h"
#include "engine/CShaderPointLight.h"
#include "engine/CShaderDirectionalLight.h"

CShaderLight::CShaderLight()
    : CBaseClassNonCopyable()
{
}

// 0x00B49320
CShaderPointLight::CShaderPointLight(const C3DVector& position, const CRGBFloatColour& colour, float intensity,
                                     const CShaderLightAttenuation& attenuation)
    : Position(position), Colour(colour), Intensity(intensity), Attenuation(attenuation)
{
}

// 0x00B49950
CShaderDirectionalLight::CShaderDirectionalLight(const C3DVector& direction, const CRGBFloatColour& colour,
                                                 const CRGBFloatColour& back_colour)
    : Direction(direction), Colour(colour), BackColour(back_colour)
{
}
