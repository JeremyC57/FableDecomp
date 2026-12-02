# CutsceneCameraPreloader

VC7.1 13.10.3077 reproduces the 936-byte function at 0x00CBF29F. The function starts or skips camera preloading, parses camera-point arguments and waits for the current region to load. The fixture links the production object and exercises 13,520 combinations of commands, preload flags, frame counts and process stops. It verifies the time code, extracted camera names, flags, frame calls and string cleanup. Linking the fixture alone leaves the camera preloader as its sole unresolved symbol.

Adding the production object to 16 existing owner and caller objects introduces zero duplicate definitions. The positive control deliberately links a second copy and introduces one. The 65-byte out-of-line CCharString::StartsWith body has identical code and relocations in the two existing callers at 0x00492381 and 0x00CBFB7D. The third caller at 0x004900F5 already emits a different pick-any body.

The imported strncmp at 0x00BFEAF8 was identified independently from the VC7.1 import member and the retail PE import for MSVCR71.dll. The function name matches the original PDB spelling.
