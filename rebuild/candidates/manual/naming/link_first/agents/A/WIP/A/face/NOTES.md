# 0x00AC8540 / 0x00AC8170 in one unit: the copy of ~_List_base<long> (home 0x0042AB73, 23 bytes)
a.cpp (ED6): explicit inline specialisation under /O2: both own functions equal to Fable.exe, copy 62 bytes (clear expanded in it).
c.cpp: no specialisation; the header's destructor is written at the end under optimize("s"): 0x00AC8170 equal, copy 23 bytes (equal), but 0x00AC8540 is 197 bytes for 133: it expands the destructor.
h.cpp: specialisation between optimize("s", on) and optimize("", on): as c.cpp. Other order of the two functions, inline_depth 1..4 around PaintSegments: as c.cpp.
b: destructor only declared: 0x00AC8170 292 for 295, 0x00AC8540 141 for 133.
So Fable.exe's two functions come out only with an /O2 body of the destructor in view, one that is called in 0x00AC8540 and expanded in 0x00AC8170. An object like that holds its own 62-byte copy, and the linker of Fable.exe took the 23-byte one of another object. This speaks for a copy that the original had too.
