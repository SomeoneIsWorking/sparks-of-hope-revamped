"""Lists what each program module imports, exports and links, from an extracted ExeFS."""

import argparse
import pathlib
import struct

import lz4.block


class Module:
    """One NSO: its decompressed image and dynamic symbols."""

    def __init__(self, path: pathlib.Path):
        raw = path.read_bytes()
        flags = struct.unpack_from("<I", raw, 0xC)[0]
        self.name = path.name
        self.build_id = raw[0x40:0x60].hex()
        self.segments = []
        image = bytearray()
        for index in range(3):
            file_offset, memory_offset, size = struct.unpack_from("<3I", raw, 0x10 + index * 0x10)
            stored = struct.unpack_from("<I", raw, 0x60 + index * 4)[0]
            data = raw[file_offset : file_offset + stored]
            if flags >> index & 1:
                data = lz4.block.decompress(data, uncompressed_size=size)
            image.extend(b"\0" * (memory_offset + size - len(image)))
            image[memory_offset : memory_offset + size] = data
            self.segments.append((memory_offset, size))
        self.bss = struct.unpack_from("<I", raw, 0x3C)[0]
        self.image = bytes(image)
        self.symbols = list(self._symbols())

    def _symbols(self):
        mod = struct.unpack_from("<I", self.image, 4)[0]
        dynamic = mod + struct.unpack_from("<i", self.image, mod + 4)[0]
        tags = {}
        while True:
            tag, value = struct.unpack_from("<QQ", self.image, dynamic)
            if tag == 0:
                break
            tags.setdefault(tag, value)
            dynamic += 16
        symtab, strtab = tags[6], tags[5]
        count = struct.unpack_from("<I", self.image, tags[4] + 4)[0]
        for index in range(1, count):
            name, info, _, section, value, size = struct.unpack_from("<IBBHQQ", self.image, symtab + index * 24)
            end = self.image.index(b"\0", strtab + name)
            yield self.image[strtab + name : end].decode(), info, section, value, size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exefs", type=pathlib.Path)
    parser.add_argument("--module", default="main")
    parser.add_argument("--exports", action="store_true", help="list defined symbols with addresses instead of imports")
    parser.add_argument("--image", type=pathlib.Path, help="also write the decompressed image here")
    arguments = parser.parse_args()
    module = Module(arguments.exefs / arguments.module)
    print(f"# {module.name} {module.build_id[:32]} segments {[(hex(a), hex(b)) for a, b in module.segments]} bss {module.bss:#x}")
    if arguments.image:
        arguments.image.write_bytes(module.image)
    for name, info, section, value, size in sorted(module.symbols):
        if arguments.exports and section:
            print(f"{value:#010x} {size:#8x} {name}")
        elif not arguments.exports and not section:
            print(name)


if __name__ == "__main__":
    main()
