# 0x00919A40, constructor of CAIStateGroup_BuyFromSeller: a form in which every copy equals its home (account A, 2026-12-27, second trial)

Replaces the first form of this folder (`novtable` on the template), which left a differing unused copy of 0x008FDA12.
Compiled with cl 13.10.3077, /O2 /Oy /W3, on the shared headers of this head. Not a kit; C builds from it. The row text is ROW_00919a40.txt.

What it needs in the two shared headers, each by a switch that is off by default (names in the row text are trial names; C chooses its own):

| Header | Switch | Change |
|---|---|---|
| engine/CAIStateGroupBase.h | T_INL | the constructor 0x008FD255 with an empty body in the class |
| engine/CAIStateGroupBase.h | T_DECL_BASE | `virtual ~CAIStateGroupBase();`, declared only (0x008FD288) |
| engine/CAIStateGroup_WorkBase.h | T_CDECL | public `CAIStateGroup_WorkBase();` declared in the template, so that the row can give the body for CAIStateGroupBase |

No `novtable`; the destructor of the template is not declared.

What each line in the row is for:

- `template<> inline ...::CAIStateGroup_WorkBase() { }` inside the size option: a written specialisation keeps the size option of its place, an implicit one takes the speed option of its user. That gives 18 bytes with the call and the table store, and it makes the table's deleting destructor 28 bytes.
- `#pragma inline_depth(1)` before the constructor: 0x0091A570 then calls 0x008FDA24 instead of expanding it to 0x008FD288. The constructor itself does not change.

Compared with Fable.exe, bytes and every relocated address:

| Function in the object | Address | Result |
|---|---|---|
| ??0CAIStateGroup_BuyFromSeller | 0x00919A40 | equal, 39 bytes |
| ??_GCAIStateGroup_BuyFromSeller | 0x0091A570 | equal, 30 bytes, calls 0x008FDA24 |
| ??0CAIStateGroupBase | 0x008FD255 | equal, 26 bytes |
| ??_GCAIStateGroupBase | 0x008FD29B | equal, 28 bytes |
| ??0CAIStateGroup_WorkBase<CAIStateGroupBase> | 0x008FDA12 | equal, 18 bytes, stores 0x01289890 |
| ??1CAIStateGroup_WorkBase<CAIStateGroupBase> | 0x008FDA24 | equal, 5 bytes |
| ??_GCAIStateGroup_WorkBase<CAIStateGroupBase> | 0x008FDA2E | equal, 28 bytes, calls 0x008FD288 |

These are all the functions in the object. The three tables 0x01288C60, 0x01289890 and 0x0128FF0C have 14 slots each, and each slot names the function at its address in Fable.exe.
Not tested here: the landing gate and the row's test.
