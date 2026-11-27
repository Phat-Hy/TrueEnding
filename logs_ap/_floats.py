import struct
for v in (-35.9, 0.0, -40.2, 2.0, 5.0):
    print('%8.2f -> %08X' % (v, struct.unpack('>I', struct.pack('>f', v))[0]))
