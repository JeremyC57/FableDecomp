// Behaviour test for 00438000 (CPlayerGui::Draw2DText(const CEnginePrimitivePrepareInfo&)): the forward hands the prepare info to the
// drawer held at +0x238, the callee stubbed (stub class names: the test models the layout only).
#include <stdio.h>
#include <string.h>
class PrepareInfoStub { public: int tag; };
static int g_calls = 0; static const void* g_this = 0; static const PrepareInfoStub* g_info = 0;
struct Draw2DTextStub { void Draw(const PrepareInfoStub& info) { ++g_calls; g_this = this; g_info = &info; } };
class PlayerGuiStub { public:
    unsigned char _pad[0x238];
    Draw2DTextStub*  PDraw2DText;                                  // +0x238 (CCountedPointer data word)
    void Draw2DText(const PrepareInfoStub& info);
};
void PlayerGuiStub::Draw2DText(const PrepareInfoStub& info) { PDraw2DText->Draw(info); }
int main(void)
{
    static PlayerGuiStub gui; Draw2DTextStub drawer; PrepareInfoStub info; info.tag = 7;
    memset(&gui, 0, sizeof(gui)); gui.PDraw2DText = &drawer;
    gui.Draw2DText(info);
    int ok = g_calls == 1 && g_this == &drawer && g_info == &info;
    printf(ok ? "PASS_00438000\n" : "FAIL_00438000\n");
    return ok ? 0 : 1;
}
