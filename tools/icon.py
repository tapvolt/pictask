"""Write a classic two-plane Workbench tool icon in big-endian order."""
from struct import pack
import sys

# DiskObject, embedded Gadget and Image. Nonzero pointers indicate inline data.
header = pack(">HH", 0xe310, 1)
gadget = pack(">IhhhhHHHIIIIiHI", 0, 0, 0, 32, 20, 4, 3, 1, 1, 0, 0, 0, 0, 0, 1)
tool = pack(">BxIIiiIII", 1, 0, 0, -2147483648, -2147483648, 0, 0, 65536)
image = pack(">hhhhhIBBI", 0, 0, 32, 20, 2, 1, 3, 0, 0)
pixels = bytearray()
for plane in range(2):
    for y in range(20):
        row = 0
        for x in range(32):
            color = 1
            if x in (1, 30) or y in (1, 18):
                color = 2
            elif 2 <= x <= 29 and 2 <= y <= 4:
                color = 3
            elif 4 <= x <= 8 and abs(y-10) == 8-x:
                color = 2
            elif 10 <= x <= 16 and y == 14:
                color = 2
            row = (row << 1) | ((color >> plane) & 1)
        pixels.extend(pack(">I", row))
with open(sys.argv[1], "wb") as output:
    output.write(header + gadget + tool + image + pixels)
