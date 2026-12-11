FableWin lib_char_string.obj has the free operator at 02F62F90. It copy-constructs the local from the left operand, calls the correctly typed append overload, copy-constructs the result, and destroys the local. Retail ends at +0x82 exclusive, followed by 14 INT3 bytes. The actual body is 130 bytes. The catalog estimates 144.

The initial shared-header source produced 126 bytes because only the append declaration was visible. Making the landed 0099F100 append body visible, as it is in the original object, produces all 130 bytes.
