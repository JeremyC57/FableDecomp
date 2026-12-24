// Leaf: ?FrameEnd@CEnginePrimitiveManagerRepeatedZSprites@@EAEXXZ
// CEnginePrimitiveManagerRepeatedZSprites::FrameEnd() -- shrink the sprite pointer vector at +0x80 to nothing (resize(0, 0)) and clear the count at +0xc0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAC320, length 43 bytes.
// Callees: vector<CEngineInternalPrimitiveRepeatedZSprite*>::resize(n, const T&) @ 0x00BAC990 (on the vector at +0x80; 0 and the fill value by reference). Shape: the fill value is a
// local in the one-word frame (`push ecx`), its zero store scheduled after the pushes; the count store is an immediate; `this` stays in esi.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE                  // resize 0x00BAC990
#include "stlport/fable_containers.h"
class CEngineInternalPrimitiveRepeatedZSprite;
class CEnginePrimitiveManagerRepeatedZSprites { public:
    unsigned char _pad[0x7c];
    std::vector<CEngineInternalPrimitiveRepeatedZSprite*> m_indices;                  // +0x80
    unsigned char      _pad8c[0x34];
    long               m_count;                    // +0xc0
    private:
    virtual void FrameEnd();
    public:
};

void CEnginePrimitiveManagerRepeatedZSprites::FrameEnd()
{
    m_indices.resize(0, 0);
    m_count = 0;
}
