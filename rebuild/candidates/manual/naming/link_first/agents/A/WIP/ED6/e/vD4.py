V=[]
for a,t in (('00431020','unsigned long'),('00431102','long'),('0043314a','bool')):
    V+=[(a,'no key check','    CheckCRC("");\n    CPers','    CPers'),(a,'other key','CheckCRC("");\n','CheckCRC("D");\n'),(a,'modes swapped','case MODE_LOAD_BINARY:\n        traits.TransferBinaryIn(*PLoadStream, value);\n        break;\n    case MODE_SAVE_BINARY:','case MODE_SAVE_BINARY:\n        traits.TransferBinaryIn(*PLoadStream, value);\n        break;\n    case MODE_LOAD_BINARY:'),(a,'default not zero','    switch (Mode) {','    traits.DefaultVal = (%s)1;\n    switch (Mode) {'%t)]
