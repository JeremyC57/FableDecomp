// CDisplayEngineInit::CDisplayEngineInit() -- zero the display-engine start-up parameters and set the pixel format to -1
// Leaf: ??0CDisplayEngineInit@@QAE@XZ
// Naming: Ego_r.pdb / FableWin.pdb ??0CDisplayEngineInit@@QAE@XZ at 0x00419270 (was the free stand-in CDisplayEngineInit(DisplayEngineState*)).
// No shared header defines CDisplayEngineInit; this row-local model keeps its HEAD fields (Ego_r: Component +0x00 .. MainGraphicBank +0x10,
// Width +0x14, Height +0x18, PixelFormat +0x1C, MeshBank +0x20; 36 bytes).
class CDisplayEngineInit { public:
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int handle;   // +0x1c
    int f20;
    int f24;
    CDisplayEngineInit();
};

CDisplayEngineInit::CDisplayEngineInit()
{
    handle = -1;
    f00 = 0;
    f04 = 0;
    f08 = 0;
    f0c = 0;
    f10 = 0;
    f14 = 0;
    f18 = 0;
    f20 = 0;
}