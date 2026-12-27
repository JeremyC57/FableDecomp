// CSampleHeaderWriter::CSampleHeaderWriter(PKSerialiseCParser* archive) -- a visitor that writes the sample records of a bank
// Leaf: ??0CSampleHeaderWriter@@QAE@PAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EE20; stores the class table 0x012B497C. Called by CRecordList<SSampleHeader>::Transfer 0x00C2F7D0.
// Identity: descriptive; this part of libpk has no PDB and no RTTI.
// Naming (kit C_BANKREC_1): the self was ??0CUnprovenTransferVisitor_00C2ED90@@QAE@PAVPKSerialiseCParser@@@Z.
#include "libpk/CBankRecordVisitors.h"

CSampleHeaderWriter::CSampleHeaderWriter(PKSerialiseCParser* archive)
    : Archive(archive), Failures(0)
{
}
