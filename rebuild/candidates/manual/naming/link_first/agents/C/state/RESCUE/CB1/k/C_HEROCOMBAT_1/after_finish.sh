# the two new thin rows (0x00453687, 0x004536A4) are added to the built kit
python3 $L/k/C_HEROCOMBAT_1/newrow.py
mkdir -p $KITS/C_HEROCOMBAT_1/logs/control; cp $L/k/C_HEROCOMBAT_1/control/* $KITS/C_HEROCOMBAT_1/logs/control/
