# Float4 assembler captured operands

Capturing expression pointers and channel masks before temporary-register
allocation improves the experimental region checkpoint from 210 to 244
bytes, with extent 9276/9258 instead of 9002/9258. Both configured historical
GCC snapshots reproduce the region record and all 444 authenticated
instruction relocations. The old recipe remains available. This is not a
strict partial or exact acceptance. All 248 unit tests pass.
