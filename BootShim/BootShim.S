#if REQUIRES_KERNEL_HEADER == 1
_Header:
  // Jump to Entry Point
  b     _Entry
  nop

  .quad PAYLOAD_BASE   // Kernel Offset
  .quad PAYLOAD_SIZE   // Kernel Size
  .quad 0              // Kernel Flags
  .quad 0              // Reserved
  .quad 0              // Reserved
  .quad 0              // Reserved
  .ascii "ARM\x64"     // Magic Number
  .long 0              // Reserved
#endif

_Entry:
  // Get Destination Payload Memory Details
  ldr   x0, =PAYLOAD_BASE
  ldr   x1, =PAYLOAD_SIZE

  // Get current Payload Memory Location
  adr   x2, _Payload

  // Compare Memory Locations
  cmp   x2, x0
  beq   _Jump

  // Save Destination Address
  mov   x5, x0

_CopyLoop:
  // Reallocate Payload
  ldp   x3, x4, [x2], #16
  stp   x3, x4, [x5], #16
  subs  x1, x1, #16

  // Continue Reallocation
  b.gt  _CopyLoop

  // Synchronize Data & Context
  dsb   sy
  isb

_Jump:
  // Jump to Payload
  br    x0

_Dead:
  // Infinite Loop
  wfi
  b     _Dead

.text
.align 4

_Payload:
