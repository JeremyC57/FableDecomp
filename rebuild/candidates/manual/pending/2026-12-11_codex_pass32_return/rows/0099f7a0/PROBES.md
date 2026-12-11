FableWin lib_char_string.obj has the free operator at 02F63180. It copy-constructs the local from the left operand, calls the correctly typed append overload, copy-constructs the result, and destroys the local. Retail ends at +0x82 exclusive, followed by 14 INT3 bytes. The actual body is 130 bytes. The catalog estimates 144.

The prior source emitted 126 bytes. Using the shared copy constructor and the original visible char-append implementation gives a 130-byte match. The earlier catalog label CWideString_AppendChar is contradicted by the PDB type, the callee and the NoStrings data operand.
