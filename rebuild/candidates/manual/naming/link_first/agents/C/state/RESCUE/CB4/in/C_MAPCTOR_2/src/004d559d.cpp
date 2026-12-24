// CTCInGameMenu::Alloc(CThing& thing) -- factory: a new CTCInGameMenu on the thing, returned as its CTCBase
// Leaf: ?Alloc@CTCInGameMenu@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D559D, 32 bytes, __fastcall, /Os (`push 0F8h ; call operator new ; test eax,eax ; je`; null block returns 0).
// Name: Ego_r.pdb and FableWin.pdb ?Alloc@CTCInGameMenu@@SIPAVCTCBase@@AAVCThing@@@Z, the static factory that CTCBase::RegisterTCs 0x004EE23F
//   registers. The constructor 0x0047DF8A is ??0CTCInGameMenu@@QAE@AAVCThing@@@Z in both.
// sizeof(CTCInGameMenu) = 0xF8; the object starts with its CTCBase.
#pragma optimize("s",on)
class CTCBase;
class CThing;
class CTCInGameMenu { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0xF8];                           // members: the constructor row 0x0047DF8A
    CTCInGameMenu(CThing& thing);                        // 0x0047DF8A
};
CTCBase* __fastcall CTCInGameMenu::Alloc(CThing& thing)
{
    return (CTCBase*)new CTCInGameMenu(thing);
}
