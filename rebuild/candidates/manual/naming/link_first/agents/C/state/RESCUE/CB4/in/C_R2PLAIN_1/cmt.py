_I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_R2PLAIN_1/'
_R=open(_I+'rows.txt').read().split(); _F='std::_Rb_global<bool>::_Rebalance_for_erase'
_G=[('the __'+_F,_F),(" (the manifest's `CMemoryAllocatorVariableSize`\n// label for it is propagated);",';'),
('unlink through the __cdecl helper @ 0x0042A34E (','unlink through '+_F+' 0x0042A34E ('),('the __cdecl unlink helper @ 0x0042A34E takes',_F+' 0x0042A34E takes'),('// Dinkumware-style tree erase:','// STLport tree erase:'),
('; catalogued as the\n//   propagated CMemoryAllocatorVariableSize::Erase)',')'),('CIntelligentPointer<CThing>>::find @ 0x00782E90','CIntelligentPointer<CThing>>\'s _M_find @ 0x00782E90')]
C=[(r,a,b) for r in _R for a,b in _G if a in open(_I+'src/'+r+'.cpp').read()]
