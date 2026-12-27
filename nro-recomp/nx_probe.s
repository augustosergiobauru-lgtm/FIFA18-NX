# Original synthetic PowerPC probe; no game code or data.
test_nx_probe:
  #_ REGISTER_IN r3 0x11
  #_ REGISTER_IN r4 0x25
  add r5,r3,r4
  xor r6,r3,r4
  mulli r7,r5,3
  cmpw r3,r4
  mfcr r8
  vaddubm v2,v0,v1
  vxor v3,v0,v1
  blr
  #_ REGISTER_OUT r5 0x36
  #_ REGISTER_OUT r6 0x34
  #_ REGISTER_OUT r7 0xa2
  #_ REGISTER_OUT r8 0x80000000
