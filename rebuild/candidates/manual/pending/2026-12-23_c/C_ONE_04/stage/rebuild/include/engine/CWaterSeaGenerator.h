#ifndef FABLE_ENGINE_CWATERSEAGENERATOR_H
#define FABLE_ENGINE_CWATERSEAGENERATOR_H
// CWaterSeaGenerator: the object that CEngineWaterRenderer::LoadSea 0x00B6D420 builds on its stack to read the sea of a map (class and LoadSea from Ego_r.pdb
// and FableWin.pdb). Fable.exe gives it 4 bytes, its constructor and destructor are empty and called; the 80 bytes of the type record belong to the
// editor's build (the members that make the sea). The one member is descriptive: nothing in Fable.exe reads it.
class CMemoryDataInputStream;
class CVertexBufferWin32;
class CIndexBuffer;

class CWaterSeaGenerator {
public:
    long m_state;                         // +0x00
    CWaterSeaGenerator();                 // 0x00BE9140
    ~CWaterSeaGenerator();                // 0x00BE9150
    void LoadSea(CMemoryDataInputStream& stream, CVertexBufferWin32& vertexBuffer, long& vertexCount, CIndexBuffer& indexBuffer, long& polyCount);   // 0x00BE91E0
};

#endif
