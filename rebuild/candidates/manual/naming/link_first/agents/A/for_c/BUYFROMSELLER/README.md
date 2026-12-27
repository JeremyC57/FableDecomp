# 0x00919A40, constructor of CAIStateGroup_BuyFromSeller: a form with whole class tables (trial of account A, 2026-12-27)

Compiled with cl 13.10.3077, /O2 /Oy /W3, on the shared headers of this head. Not a kit; C builds from it.

What the trial changes in the two shared headers (each by a switch that is off by default):

| Header | Change |
|---|---|
| engine/CAIStateGroupBase.h | the constructor 0x008FD255 with an empty body in the class; the destructor 0x008FD288 declared only |
| engine/CAIStateGroup_WorkBase.h | the destructor 0x008FDA24 of the class template declared only; `__declspec(novtable)` on the template (scaffolding: Fable.exe stores no table of this class here, and without it the object gets a table and a 30-byte copy of 0x008FDA2E, 28 bytes) |

The row, with `#pragma optimize("s", on)` around the includes and the class and `#pragma optimize("", on)` before the constructor:

    class CAIStateGroup_BuyFromSeller : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
    public:
        CAIStateGroup_BuyFromSeller();
        virtual void Update();
        virtual void Cleanup();        // UAE in the PDBs
        virtual bool IsRunnable();     // UAE in the PDBs
    private:
        long FrameLastBought;
    };

Compared with Fable.exe, bytes and every relocated address:

| Function in the object | Address | Result |
|---|---|---|
| ??0CAIStateGroup_BuyFromSeller | 0x00919A40 | equal, 39 bytes |
| ??_GCAIStateGroup_BuyFromSeller | 0x0091A570 | equal, 30 bytes, calls ~CAIStateGroup_WorkBase 0x008FDA24 |
| ??_GCAIStateGroupBase | 0x008FD29B | equal, 28 bytes |
| ??0CAIStateGroupBase | 0x008FD255 | equal, 26 bytes |

Both tables, 0x01288C60 and 0x0128FF0C, have 14 slots, each with the function at its address in Fable.exe.
The trial had Cleanup and IsRunnable protected; the PDBs have them public, so the two names must be compiled again.
Left over: one unused copy of the constructor of CAIStateGroup_WorkBase, 26 bytes with the base constructor expanded; its home 0x008FDA12 has 18 bytes.
