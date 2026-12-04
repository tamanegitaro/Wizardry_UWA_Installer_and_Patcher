"""UWA Tools launcher icon swap (used for UWA Installer 1.0.6).
Replaces the icon images inside a built launcher EXE with the images of a new .ico file of the
same layout (same sizes; BMP images must have the same length, the PNG may be shorter).
Only RT_ICON data and the matching RT_GROUP_ICON sizes change; code and metadata do not."""
import struct, sys, pefile
exe_path, ico_path, out_path = sys.argv[1:4]
data = bytearray(open(exe_path, 'rb').read())
pe = pefile.PE(data=bytes(data))
ico = open(ico_path, 'rb').read()
n = struct.unpack_from('<H', ico, 4)[0]
new = []
for i in range(n):
    w, h, c, r, pl, bc, sz, off = struct.unpack_from('<BBBBHHII', ico, 6 + 16 * i)
    new.append(((w or 256), ico[off:off + sz]))
icons = {}; group = None
for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
    for e in t.directory.entries:
        for l in e.directory.entries:
            de = l.data.struct
            if t.id == pefile.RESOURCE_TYPE['RT_ICON']: icons[e.id] = de
            elif t.id == pefile.RESOURCE_TYPE['RT_GROUP_ICON']: group = de
assert group is not None and len(icons) == n, (len(icons), n)
gofs = pe.get_offset_from_rva(group.OffsetToData)
cnt = struct.unpack_from('<H', data, gofs + 4)[0]; assert cnt == n
for k in range(cnt):
    eo = gofs + 6 + 14 * k
    w = data[eo] or 256
    size_old = struct.unpack_from('<I', data, eo + 8)[0]; icon_id = struct.unpack_from('<H', data, eo + 12)[0]
    de = icons[icon_id]; fo = pe.get_offset_from_rva(de.OffsetToData)
    assert de.Size == size_old
    img = [b for (nw, b) in new if nw == w]; assert len(img) == 1, w
    img = img[0]
    if img[:4] == b'\x89PNG':
        assert len(img) <= de.Size, ('PNG too large', w, len(img), de.Size)
    else:
        assert len(img) == de.Size, ('BMP size differs', w)
    data[fo:fo + de.Size] = img + b'\0' * (de.Size - len(img))
    # new sizes: resource data entry and group directory entry
    struct.pack_into('<I', data, de.get_file_offset() + 4, len(img))   # IMAGE_RESOURCE_DATA_ENTRY.Size
    struct.pack_into('<I', data, eo + 8, len(img))
# the PE checksum is 0 in these builds (not used for user-mode EXEs) and stays 0
open(out_path, 'wb').write(data)
print('ok', out_path)
