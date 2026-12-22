# DATA_VALUES_1: wrong float constants, 28 rows of the list plus 0080dc90

Second half: DATA_VALUES_2 (the six globals, todB, optional text repairs). No row is in both.
rows.tsv = one line per row; edits.patch = the exact change against wt_coord; src/ and test/ = whole files after the change.

READ = read in Fable.exe, a source file or a library. INFERRED = concluded, not proven. Nothing here was compiled or run.
Every constant below was compared bit for bit with the exe (struct; a turns formula is computed as float quotient times double).
All 28 list rows are real errors; the list is right on every line.
0x0122DEDC is float 0.0 (00000000). -1.0f is the next word, 0x0122DEE0, and 1.0f is 0x0122DED8.

## Code choice
- READ: retail loads 0.0f and 1.0f from the pool in these rows (no fldz / fld1), and landed neighbours spell them plainly.
- INFERRED: no value here changes the instructions. The rows that change more than a literal are marked under risk.

## Rows
| rows | evidence (READ) | edit | risk |
|---|---|---|---|
| 006d72d0 006d7430 006d77c0 006d7de0 006d7e10 006d7f20 006d80e0 006d86d0 | fadd qword [01237F00] = double 1.0, 12 places | + 0.5 -> + 1.0 | low: landed 006d6570, 006d74b0, 006d8580 have + 1.0. The multiplier is whole units plus one, not rounding: test cases change |
| 0056eb48 | 0056eb5c fld [0122DEDC]; fucompp | == -1.0f -> == 0.0f | low for bytes (0054ba20, 0054bbb0 have the pattern); a zero step stops the animation, the stop case of the test was wrong |
| 00c0aad0 | 00c0ab13 fld [0122DEDC]; ret 4 | return 100.0f -> 0.0f | low; the test asserted 100.0f |
| 00cfd6c0 00da4e30 | two loads of [0122DEDC] each, then fadd 90.0f | -1.0f -> 0.0f in GetHeading | low. Second source: landed 004aaa40 GetAngleXY (same slot 10) returns 0.0f. Naming remark only: GetHeading is really GetAngleXY |
| 0082fed0 0082ff70 00830000 | fcomp dword [0129BA3C] = 1e-4 | > 0.0f -> > DELTA_NOTIONAL_ZERO | low; three PDBs name the address; the name is bound already |
| 00a57f70 | 00a57fe6 fsub dword [0129BA3C] | 1e-5f -> DELTA_NOTIONAL_ZERO | low. The test links the row object, so it now defines the constant itself. Literal 1e-4f is the fallback |
| 00427216 | 0042781f fmul [01230788] = 3e124925 | 0.142857f -> 0.142857149f | none; spelling of landed 0057a6b8 |
| 00657240 | 00657263 fcomp [0123003C] = 25.0 | 10.0f -> 25.0f | none for bytes; the comment said the value cannot be recovered; the test's frame 120 is now inside |
| 00661d70 | 00661e41 fld qword [0125AAE0]; fcos | cos(..) -> GFCos(20.0f / 360.0f) | MEDIUM: new include engine/GFCos.h. Fallback, literal only: (float)cos(0.34906586271325146) |
| 0080c140 | 0080c15c fld qword [01272318]; fcos | cos(0.43633232f) -> GFCos(25.0f / 360.0f) | MEDIUM: GFCos.h brings <math.h>, which this file avoided (float overload adds an fxch). GFCos calls the double cos. Fallback: keep the old two lines and cos(0.43633234594658177) |
| 0080dc90 | loads nothing itself; carries a copy of 0080c140 | same value as a double literal | low. Not in the list |
| 008c6db0 | 008c70be fld qword [01281528]; fcos = 1.0471975803375246 | cos(1.0471976f) -> that literal | TRAP: GFCos(60.0f / 360.0f) gives 1.0471976115464443, another pool entry (01261DC8), and is wrong. The original expression is unknown |
| 007e1fc0 | 007e2159 fcomp [012700FC] = 41fae147 | 31.36f -> 5.6f * 5.6f | low; the square is INFERRED. Fallback 31.359999f |
| 0087f3a0 | 0087f3e6 fcomp [01277D30] = 3d23d70b | 0.04f -> 0.2f * 0.2f | low; the square is INFERRED. Fallback 0.040000003f |
| 00875b10 | 00875da7 fmul qword [0124F2B8] = 6.2831854820251465 | 6.283185307179586 -> (double)6.2831855f | low; same two pi as engine/GFCos.h |
| 00add920 | 00addb92 fmul qword [0129F0B0] = 0.75 | step *= 0.5 -> 0.75 | none for bytes. The test keeps its limits; a python model of it still passes every check |
| 00c599c0 | four fmul [012B8F70] = 42652ee0 | 57.29578f -> 57.295776f | none; tolerance of the test is 0.01 |
| 00c78150 | [012BF1B4] = 3f666667, [012BF1B0] = 3f169696 | 0.9f -> 0.90000004f, 0.5882353f -> 0.58823526f | none; the SDK library CODAApi.lib holds both constants. The integers of the test stay (python model) |
| 009a25d0 (3 lines) | 009a2c12 0.01f; 009a2dda 1/1024 (width); 009a2de8 1/512 (height) | 1/64 -> 0.01f; 1/256 -> 1/1024 and 1/512 | MEDIUM for meaning: Scale is a percentage, the cache texture is 1024 x 512 (READ from the stack slots, fits 16 x 8 cells). The row header says FITTED: watch the pool order |

## 006d7e10 has a second fix in the draft
Its own Find body goes and it calls std::__find 006bcc10 (draft of FIND_POINTER_PAIR, CALL_TARGETS line 006d7e10). Land it with, or after, FIND_POINTER_PAIR, and do not build it there again. Without that sheet undo the Find part only.

## Tests
27 tests change; 00cfd6c0 and 00da4e30 do not use the number. New cases fail with the old value: 006d7430 (param 4), 006d7de0 (6), 006d80e0 (8), 0056eb48 (step -1 animates), 00657240 (frames 124 / 125), the three speed rows (0.00005), 009a25d0 (far UVs). A python model checked 00c78150 and 00add920; all others were worked out by hand.

## Other places
One row includes an edited file: 01210e2c (unwind funclet) includes 00c0aad0, so rebuild it too; its text needs no edit. No other include of these files in rebuild/src or rebuild/include. No header states a wrong number; the wrong comments in the rows and tests are in the drafts. docs/ was searched for the pool addresses only.

STATUS: ready to build; all 29 rows are claimed for B
CHECKED AT 919b436b3aeabd7fd028a09784a27b6313c26ac2
