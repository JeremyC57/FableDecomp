// Behaviour test for 0x00B6CA10 CEngineLandscapeRenderer::PeekSceneFilterFlags() const, linked with the row object.
#include <stdio.h>
#include <string.h>

class CEngineLandscapeRenderer { public:
    virtual unsigned long PeekSceneFilterFlags() const;
    CEngineLandscapeRenderer();   // never called: the object is raw memory, so no class table is needed
};

int main()
{
    unsigned char raw[0x600];
    memset(raw, 0, sizeof(raw));
    const CEngineLandscapeRenderer* renderer = (const CEngineLandscapeRenderer*)raw;
    if (renderer->CEngineLandscapeRenderer::PeekSceneFilterFlags() != 1) return 1;
    printf("LANDSCAPE_RENDERER_SCENE_FILTER_FLAGS_TEST PASS\n");
    return 0;
}
