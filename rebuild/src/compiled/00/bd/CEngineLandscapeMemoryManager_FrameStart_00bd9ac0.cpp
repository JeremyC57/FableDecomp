// Leaf: ?FrameStart@CEngineLandscapeMemoryManager@@QAEXXZ
class CEngineLandscapeMemoryManager { public: void FrameStart();
    char pad0[0x34];
    int frame;
    char pad1[0x40 - 0x34 - 4];
    unsigned char flag;
};

void CEngineLandscapeMemoryManager::FrameStart()
{
    frame = (frame + 1) % 3;
    flag = 1;
}