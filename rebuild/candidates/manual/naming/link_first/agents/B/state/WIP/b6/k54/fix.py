exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())
O=[]
oracle(O); catalog([])
findings2([a for a,_ in O],{}); diffcopy('k54')
logs('k54/DEFINERS.tsv')
wr('NOHOME_BOOK.tsv','symbol\tshape\tsource\tnote\n'
'??_GCMovableResource@@UAEPAXI@Z\taddr:009d5110\tB_LOCALDETAIL_DTOR\tslot 0 of the CMovableResource class table 0x0129B860, which 0x00BDF720 stores; no landed row\n')
