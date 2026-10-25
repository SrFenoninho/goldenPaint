#!/usr/bin/env python3
import sys
import struct
import zlib
import zipfile
import argparse

def create_png_bytes(width, height, r, g, b, a):
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xffffffff)

    header = b"\x89PNG\r\n\x1a\n"
    ihdr = chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
    raw = bytearray()
    pixel = bytes([r, g, b, a])
    line = pixel * width
    for _ in range(height):
        raw.append(0)
        raw.extend(line)
    idat = chunk(b"IDAT", zlib.compress(bytes(raw)))
    iend = chunk(b"IEND", b"")
    return header + ihdr + idat + iend

def main():
    parser = argparse.ArgumentParser(description="Gerador independente de ficheiros OpenRaster de teste")
    parser.add_argument("--output", "-o", required=True, help="Caminho do ficheiro .ora a gerar")
    args = parser.parse_args()

    out_path = args.output

    # Cria arquivo ZIP
    with zipfile.ZipFile(out_path, mode="w") as z:
        # 1. mimetype: sem compressao (ZIP_STORED) e primeira entrada
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)

        # 2. stack.xml: no OpenRaster a primeira camada declarada e a de cima
        xml_content = (
            '<?xml version="1.0" encoding="UTF-8"?>\n'
            '<image w="40" h="40" version="0.0.1">\n'
            '  <stack>\n'
            '    <layer name="Camada &amp; Âncora" src="data/layer2.png" opacity="0.8" visibility="visible" composite-op="svg:multiply" x="0" y="0"/>\n'
            '    <layer name="Camada Escondida" src="data/layer1.png" opacity="0.5" visibility="hidden" composite-op="svg:screen" x="-5" y="-5"/>\n'
            '    <layer name="Camada Fundo" src="data/layer0.png" opacity="1.0" visibility="visible" composite-op="svg:src-over" x="0" y="0"/>\n'
            '  </stack>\n'
            '</image>\n'
        ).encode("utf-8")
        z.writestr("stack.xml", xml_content, compress_type=zipfile.ZIP_DEFLATED)

        # 3. data/layer2.png (40x40, verde)
        png2 = create_png_bytes(40, 40, 0, 200, 0, 255)
        z.writestr("data/layer2.png", png2, compress_type=zipfile.ZIP_DEFLATED)

        # 4. data/layer1.png (30x30, azul, com offset -5,-5)
        png1 = create_png_bytes(30, 30, 0, 0, 220, 255)
        z.writestr("data/layer1.png", png1, compress_type=zipfile.ZIP_DEFLATED)

        # 5. data/layer0.png (40x40, branco)
        png0 = create_png_bytes(40, 40, 255, 255, 255, 255)
        z.writestr("data/layer0.png", png0, compress_type=zipfile.ZIP_DEFLATED)

        # 6. mergedimage.png (40x40)
        png_merged = create_png_bytes(40, 40, 0, 200, 0, 255)
        z.writestr("mergedimage.png", png_merged, compress_type=zipfile.ZIP_DEFLATED)

        # 7. Thumbnails/thumbnail.png (32x32)
        png_thumb = create_png_bytes(32, 32, 0, 200, 0, 255)
        z.writestr("Thumbnails/thumbnail.png", png_thumb, compress_type=zipfile.ZIP_DEFLATED)

    print(f"Ficheiro de teste gerado com sucesso: {out_path}")

if __name__ == "__main__":
    main()
