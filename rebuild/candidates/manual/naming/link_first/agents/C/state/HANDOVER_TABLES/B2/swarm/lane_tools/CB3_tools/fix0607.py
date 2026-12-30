import os
def go(k,P):
    p=os.environ['KITS']+f'/{k}/README.md'; t=open(p).read()
    for a,b in P: assert t.count(a)==1,(k,t.count(a),a); t=t.replace(a,b)
    open(p,'w').write(t)
go('C_SCRIPTTAB_06',[("The difference: 24 slots are in the base class table that comes with the shared header in 0x00D12CB0, 0x00D7C700 and 0x00DC2570 (8 each, no line in the row), and 6 lines","The difference: 24 slots are in 0x00D12CB0, 0x00D7C700 and 0x00DC2570, where the shared header declares the functions (4 in the class's own table and 4 in its base class's, each; no line in the row), and 6 lines"),
 ("Ego_r.pdb has 267 of them with the same symbol;","Ego_r.pdb has 267 of them with the same symbol: 266 in `egor_obj_functions.tsv` and one more only in `egor_pdb_names.tsv`. (Counted over the 265 new lines and `egor_obj_functions.tsv` alone it is 260.) As for the rest,")])
go('C_SCRIPTTAB_07',[("Ego_r.pdb has 201 of them with the same symbol;","Ego_r.pdb has 201 of them with the same symbol: 193 in `egor_obj_functions.tsv` and 8 more only in `egor_pdb_names.tsv`. As for the rest,"),
 ("so they are not kit rows.","so they are not kit rows. Gate step 4 compiles them all the same (181 objects for the 174 rows).")])
