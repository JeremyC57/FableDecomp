# n7.py : cures of the reading before the hand-over: needless casts out of 00bdcbb0; 00b6d420 takes the real buffer classes. Runs at the end of n6.py
def ed(a,L):
    p=ST+src(a); s=text(p).replace('\r','')
    for x,y,n in L:
        assert s.count(x)==n,(a,x); s=s.replace(x,y)
    whole(a,s)
ed('00bdcbb0',[('(enum LANDSCAPE_EDGE_STRIP_SIDE)((enum LANDSCAPE_EDGE_STRIP_SIDE)(direction))','direction',11)])
ed('00b6d420',[('struct CIndexBuffer_00b6d420 { unsigned char _body[0x14]; };\nstruct CVertexBufferWin32_00b6d420 { unsigned char _body[0x34]; };\n\n#include "engine/CWaterSeaGenerator.h"\n','#include "engine/CIndexBuffer.h"\n#include "engine/CVertexBufferWin32.h"\n#include "engine/CWaterSeaGenerator.h"\n',1),
 ('CIndexBuffer_00b6d420       Sea','CIndexBuffer                Sea',1),('CVertexBufferWin32_00b6d420 Sea','CVertexBufferWin32          Sea',1),
 ('*((&stream)), *(class CVertexBufferWin32*)(&SeaBackgroundVertexBuffer)','stream, SeaBackgroundVertexBuffer',1),('*(class CIndexBuffer*)(&SeaBackgroundIndexBuffer)','SeaBackgroundIndexBuffer',1)])
