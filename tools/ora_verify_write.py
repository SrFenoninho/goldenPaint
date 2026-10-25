#!/usr/bin/env python3
import sys
import zipfile
import zlib
import struct
import binascii

# Gerador OpenRaster conforme com a especificacao oficial:
# https://openraster.org/baseline/layer-stack-spec.html

def make_png(width, height, r, g, b, a):
    raw = b''.join(b'\x00' + bytes([r, g, b, a]) * width for _ in range(height))
    idat_data = zlib.compress(raw)
    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', binascii.crc32(tag + data) & 0xffffffff)
    ihdr = chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0))
    idat = chunk(b'IDAT', idat_data)
    iend = chunk(b'IEND', b'')
    return b'\x89PNG\r\n\x1a\n' + ihdr + idat + iend

def create_verify_ora(output_path):
    w, h = 100, 100
    # PNGs para camadas
    png_top = make_png(w, h, 0, 0, 255, 220)    # Azul
    png_mid = make_png(w, h, 0, 255, 0, 200)    # Verde
    png_bottom = make_png(w, h, 255, 0, 0, 255) # Vermelho
    png_merged = make_png(w, h, 120, 80, 180, 255)
    png_thumb = make_png(64, 64, 120, 80, 180, 255)

    # stack.xml segundo a especificacao OpenRaster (https://openraster.org/baseline/layer-stack-spec.html):
    # As camadas estao ordenadas do topo para o fundo (top-to-bottom):
    # 1a camada no XML = camada do topo
    # 2a camada no XML = camada do meio
    # 3a camada no XML = camada do fundo
    stack_xml = """<?xml version="1.0" encoding="UTF-8"?>
<image version="0.0.3" w="100" h="100">
  <stack>
    <layer name="Topo &amp; Brilho: Água" src="data/layer2.png" x="5" y="5" opacity="0.85" visibility="visible" composite-op="svg:src-over"/>
    <layer name="Meio &amp; Sombra: Maçã" src="data/layer1.png" x="-10" y="-15" opacity="0.6" visibility="hidden" composite-op="svg:multiply"/>
    <layer name="Fundo &amp; Raiz: Coração" src="data/layer0.png" x="0" y="0" opacity="1.0" visibility="visible" composite-op="svg:src-over"/>
  </stack>
</image>
""".encode('utf-8')

    with zipfile.ZipFile(output_path, 'w') as zf:
        # 1. mimetype obrigatoriamente primeiro e sem compressao
        zf.writestr('mimetype', b'image/openraster', compress_type=zipfile.ZIP_STORED)
        # 2. stack.xml
        zf.writestr('stack.xml', stack_xml, compress_type=zipfile.ZIP_DEFLATED)
        # 3. dados das camadas
        zf.writestr('data/layer2.png', png_top, compress_type=zipfile.ZIP_DEFLATED)
        zf.writestr('data/layer1.png', png_mid, compress_type=zipfile.ZIP_DEFLATED)
        zf.writestr('data/layer0.png', png_bottom, compress_type=zipfile.ZIP_DEFLATED)
        # 4. imagem composta e miniatura
        zf.writestr('mergedimage.png', png_merged, compress_type=zipfile.ZIP_DEFLATED)
        zf.writestr('Thumbnails/thumbnail.png', png_thumb, compress_type=zipfile.ZIP_DEFLATED)

    print(f"Ficheiro OpenRaster criado com sucesso em: {output_path}")

if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else 'teste_verificador.ora'
    create_verify_ora(out)
