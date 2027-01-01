"""mksrc.py ROWS : sources of C_USED_6 into w/F6/src: DeleteData of the counted pointer is only declared, so the row stores the address of the one of Fable.exe"""
import sys,os,re; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
for a in sys.argv[1:]:
    s=open(W+'rebuild/src/compiled/'+C()[a]['Source'],encoding='latin1',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'
    i='#include "engine/CCountedPointer.h"'; assert s.count(nl+i)==1,a
    s=s.replace(nl+i,nl+'#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // DeleteData is 0x00429F43 in Fable.exe and calls ~CAction 0x0053FD00'+nl+i)
    open('w/F6/src/%s.cpp'%a,'w',encoding='latin1',newline='').write(s)
