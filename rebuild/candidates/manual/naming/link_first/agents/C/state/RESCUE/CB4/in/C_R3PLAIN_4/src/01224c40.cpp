// dynamic initializer for const unsigned short* g_pszIndicatior @ 0x0143E8C0 = g_aszIndicator[0]
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224C40, 11 bytes: mov eax,[013AC74C] ; mov [0143E8C0],eax ; ret.
// Source: DirectX SDK DXUT ImeUi.cpp file scope, `LPCTSTR g_pszIndicatior = g_aszIndicator[0];` (the SDK's spelling), the array defined
//   above it; the same two names are in the landed rows 0x00CB2F80 and 0x00CB37A0.
extern const unsigned short* g_aszIndicator[];         // 0x013AC74C

const unsigned short* g_pszIndicatior = g_aszIndicator[0];
