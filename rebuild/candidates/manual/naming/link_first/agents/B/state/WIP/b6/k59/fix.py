exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
T='an STLport template instance (README)'
oracle([('004dd32b','std::_Rb_tree<EObjectAugmentationType, CDefString>::~_Rb_tree'),('004dd42f','std::_Rb_tree<long, float>::~_Rb_tree'),('004dd470','std::_Rb_tree<CDefString, long>::~_Rb_tree'),
('004e6df5','std::_Rb_tree<long, CEnginePrimitiveHandle>::~_Rb_tree'),('004dbb49','std::_Rb_tree_base<CDefString, long>::_Rb_tree_base'),('004dd446','std::_Rb_tree<CDefString, long>::_Rb_tree'),
('004df974','std::map<CDefString, long>::map'),('0090b7d0','std::_List_base<LHNetworkLib::DatagrammPacket*>::~_List_base')])
catalog([(a,'_global','std',T) for a in ('004dbb49','004dd32b','004dd42f','004dd446','004dd470','004e6df5')]
+[('004df974','std::map<T_004df974>','std',T),('0090b7d0','std::list<LHNetworkLib::DatagrammPacket*,std::allocator<LHNetworkLib::DatagrammPacket*>>','std',T)])
findings2(['004dbb49','004dd32b','004dd42f','004dd446','004dd470','004e6df5','004df974','0090b7d0'],{})
wr('NOHOME_BOOK.tsv','symbol\tshape\tsource\tnote\n'+''.join(f"{s}\taddr:{a}\tB_TREE_DTOR_1\tretail's {n} of this type: the 5-byte jump to 0x{b}, the only jump to that address; no landed row\n" for s,a,n,b in (
('??1?$list@PAUDatagrammPacket@LHNetworkLib@@V?$allocator@PAUDatagrammPacket@LHNetworkLib@@@std@@@std@@QAE@XZ','0090b970','~list','0090B7D0'),)))
logs('k59/OUTDIFF.txt')
diffcopy('k59')
