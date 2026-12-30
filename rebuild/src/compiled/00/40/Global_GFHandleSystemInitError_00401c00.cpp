// GFHandleSystemInitError(unsigned long errorCode) -- tells the player why the start of the system failed
// Leaf: ?GFHandleSystemInitError@@YGXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401C00, 744 bytes and the table of the switch.
// Name: as before (reloc bindings).
// The local struct of string slots and the casts of the earlier text are gone: the plain statements give the same bytes.
#include "fable_gfuninitialise.h"

void FABLE_STDCALL GFHandleSystemInitError(unsigned long errorCode)
{
    CCharString app_name("Fable", -1);
    switch (errorCode) {
    case 2:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + " was unable to initialise the display. If you are running in a window, make sure the pixel depth is correct, and that your 3D card can run in a window. Use the -fullscreen option to force fullscreen, and/or -forceprimary if you have a secondary 3D accelerator you wish to ignore. Otherwise, make sure you have closed down all other applications and try again.");
        break;
    case 4:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise a window. You may need to reboot your machine.");
        break;
    case 16:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise DirectX. You may need to reboot your machine.");
        break;
    case 5:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to access the hard disc. Lord knows why.");
        break;
    case 17:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise the network manager.");
        break;
    case 12:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise the input manager.");
        break;
    case 6:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise a joystick. Please make sure you have one connected.");
        break;
    case 10:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise a mouse. Please make sure you have one connected.");
        break;
    case 13:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise a your 3D card. If you are running in a window, make sure the pixel depth is correct, and that your 3D card can run in a window. Otherwise, make sure you have closed down all other applications and try again.");
        break;
    case 14:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise debugging information. Lord knows why.");
        break;
    case 15:
        GFGetSystemManager()->DisplayCriticalMessage(app_name + "  was unable to initialise. Lord knows why.");
        break;
    default:
        GFGetSystemManager()->DisplayCriticalMessage("Unknown initialisation error. Bugger.");
        break;
    }
}
