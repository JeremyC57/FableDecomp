// CDriverRecordWriter::CDriverRecordWriter(PKSerialiseCParser* archive) -- a visitor that writes the driver records of a bank
// Leaf: ??0CDriverRecordWriter@@QAE@PAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EE40; stores the class table 0x012B4984. Called by CRecordList<SDriverRecord>::Transfer 0x00C2FA20.
// Identity: descriptive; this part of libpk has no PDB and no RTTI.
// Naming (kit C_BANKREC_1): the self was ??0CUnprovenTransferVisitor_00C2EDC0@@QAE@PAVPKSerialiseCParser@@@Z.
#include "libpk/CBankRecordVisitors.h"

CDriverRecordWriter::CDriverRecordWriter(PKSerialiseCParser* archive)
    : Archive(archive), Failures(0)
{
}
