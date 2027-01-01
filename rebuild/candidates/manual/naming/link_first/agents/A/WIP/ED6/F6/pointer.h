extern "C" UIPointer* __fastcall NewPointerOfRow(UIPointer* self, int, UIAction* action);
#pragma comment(linker, "/alternatename:@NewPointerOfRow@12=??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z")
static bool UIPointerIsRight()                                      // the constructor in the object: an action, none, and no memory for the count block
{
    UIAction action; UIPointer p[2]; bool right = true;
    for (int i = 0; i < 3; ++i) {
        UIAction* data = i == 1 ? 0 : &action;
        p[0].Data = p[1].Data = (UIAction*)0x55; p[0].Info = p[1].Info = (UIBlock*)0x55;
        g_ui_new_count = 0; g_ui_no_memory = i == 2;
        right = NewPointerOfRow(p, 0, data) == p && p[0].Data == data && p[1].Data == (UIAction*)0x55 && p[1].Info == (UIBlock*)0x55 && g_ui_new_count == (i != 1) && right;
        right = (i ? p[0].Info == 0 : p[0].Info && p[0].Info->RefCount == 1 && p[0].Info->Data == data) && right;
        g_ui_no_memory = false;
        if (i == 0) operator delete(p[0].Info);
    }
    g_ui_new_count = g_ui_freed_count = 0;
    if (!right) printf("the constructor of the pointer is wrong\n");
    return right;
}
