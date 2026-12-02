# Hero Souls definition fill insertion

The selected 493-byte body passed 8,550 independently linked cases on VC7.1 RTM. The fixture checks every insertion position, both capacity paths, repeated insertions, aliases to each original element, preserved values and balanced string lifetimes. The largest starting size is eight elements. A separate 57-byte copy constructor matches the real helper at 00F27060. Linking that constructor and the fixture alone leaves only the selected fill function unresolved.

The physical 325-byte overflow function at 00F27A10 has also been reproduced from the shared STLport definitions and engine class. Its four element-copy calls all reach 00F27060. Retail expands the clear pass, including virtual destruction and deallocation. The archived overflow profile reproduces these bytes. It gives a 445-byte primary. The exact 493-byte primary still emits a different overflow copy. Definition-order and extern-template controls are included in the measurement table.

The vtable introduces a second distinction. The ordinary implicit destructor profile emits a 54-byte deleting destructor. Declaring the ordinary destructor out of line reproduces all 30 bytes at 00F270B0 and its calls to the ordinary destructor and operator delete, but changes the fill function. These independently exact bodies do not yet constitute a verified combined unit.
