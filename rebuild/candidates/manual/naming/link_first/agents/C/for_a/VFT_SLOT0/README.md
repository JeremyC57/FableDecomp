# Proposal for vtgate2.py: a class table's slot 0 is a function

`_retail_vft` finds two tables for CAIStateGroup_MeleeCombatNearbyBase and vtgate2 stops with "retail vftable ambiguous 0128b954,01449880".

- 0x0128B954 is the table: .rdata, slot 0 = 0x008FF972, and code stores its address.
- 0x01449880 is chance: it lies in section _PDATA, the dword there is 0x0241020A (no code address), and nothing refers to it.

The patch asks in addition that the dword behind the locator lies in .text. It applies to the present head.

Measured with a separate script over all type names in Fable.exe: 2,529 classes have a table at offset 0; this class is the only one with more
than one, and 0x01449880 is the only table whose slot 0 is outside .text. Both versions of the function were run on this class and on 150 others
picked at random: only this class's answer changes.
