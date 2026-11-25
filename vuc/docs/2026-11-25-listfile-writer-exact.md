# November 25: ListFile writer exact closure

ListFile::WriteToFile at 0x0805abc0 now reproduces 1071/1071
instruction bytes, 58 authenticated relocations and 262 verified
literal bytes under both configured GCC 3.3.3 snapshots with
-O2 -frename-registers.

The previous 1001/1071 checkpoint placed GetNumLines before
WriteToFile, unlike the original ELF. Restoring the original
Generate, PrintLine, Print, WriteToFile, GetNumLines method order
raises the score to 1070/1071 (sole difference at offset 332).
Writing the line index, separator, text and std::endl in one
stream insertion expression restores the final byte.

The new owner is match-only. Neighboring functions retain their
independent acceptance; the entire ListFile source unit is not
claimed exact. Literal verification includes the actual 256-byte
zero-filled Generate buffer initializer and both three-byte strings.

Negative controls for Translate_Translate (unchanged 649/673):
module-slot-owner (60 cases), module-real-predecessors (42),
module-chained-append (84), module-list-contract (64) and
module-historical-scheduler (57). Original append slot ownership,
real preceding fragment and declaration translation, chained
append expressions, reference contracts and historical CPU
scheduling hypotheses did not close the final 24 bytes.

Inventory: 250 exact (35,641 bytes), 21 partials
(12,249/17,264 bytes), 27 unresolved including six zero-sized.
No machine-code patches, forced registers or matcher changes.
Whole executable remains unavailable.
