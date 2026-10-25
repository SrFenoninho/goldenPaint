#!/usr/bin/env python3
import os
import sys
import zipfile
import zlib
import struct
import binascii

def make_png(width, height, r=100, g=100, b=100, a=255):
    raw = b''.join(b'\x00' + bytes([r, g, b, a]) * width for _ in range(height))
    idat_data = zlib.compress(raw)
    def chunk(tag, data):
        return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', binascii.crc32(tag + data) & 0xffffffff)
    ihdr = chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0))
    idat = chunk(b'IDAT', idat_data)
    iend = chunk(b'IEND', b'')
    return b'\x89PNG\r\n\x1a\n' + ihdr + idat + iend

def generate_hostiles(outdir):
    os.makedirs(outdir, exist_ok=True)
    tiny_png = make_png(4, 4)

    # 1. Ficheiro vazio
    with open(f"{outdir}/hostil_01_vazio.ora", "wb") as f:
        pass

    # 2. Nao ZIP
    with open(f"{outdir}/hostil_02_nao_zip.ora", "wb") as f:
        f.write(b"Nao sou um arquivo zip nem de perto nem de longe.")

    # 3. ZIP truncado a meio
    valid_buf = bytearray()
    with zipfile.ZipFile(f"{outdir}/temp_valid.zip", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack/></image>")
    with open(f"{outdir}/temp_valid.zip", "rb") as f:
        valid_buf = f.read()
    os.remove(f"{outdir}/temp_valid.zip")
    with open(f"{outdir}/hostil_03_zip_truncado.ora", "wb") as f:
        f.write(valid_buf[:len(valid_buf)//2])

    # 4. Sem mimetype
    with zipfile.ZipFile(f"{outdir}/hostil_04_sem_mimetype.ora", "w") as z:
        z.writestr("stack.xml", b"<image w='10' h='10'><stack/></image>")

    # 5. Mimetype comprimido
    with zipfile.ZipFile(f"{outdir}/hostil_05_mimetype_comprimido.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_DEFLATED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack/></image>")

    # 6. Mimetype fora de ordem (segunda entrada)
    with zipfile.ZipFile(f"{outdir}/hostil_06_mimetype_fora_de_ordem.ora", "w") as z:
        z.writestr("primeiro.txt", b"dummy")
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)

    # 7. Sem stack.xml e sem mergedimage.png
    with zipfile.ZipFile(f"{outdir}/hostil_07_sem_stack_xml.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("ficheiro.txt", b"sem stack e sem merged")

    # 8. XML invalido (sintaxe quebrada)
    with zipfile.ZipFile(f"{outdir}/hostil_08_xml_invalido.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer unclosed")

    # 9. XML com entidades (bomba de expansao)
    xml_bomb = (
        '<?xml version="1.0"?>\n'
        '<!DOCTYPE lolz [\n'
        ' <!ENTITY lol "lol">\n'
        ' <!ELEMENT lolz (#PCDATA)>\n'
        ' <!ENTITY lol1 "&lol;&lol;&lol;&lol;&lol;&lol;&lol;&lol;&lol;&lol;">\n'
        ' <!ENTITY lol2 "&lol1;&lol1;&lol1;&lol1;&lol1;&lol1;&lol1;&lol1;&lol1;&lol1;">\n'
        ']>\n'
        '<image w="10" h="10"><stack><layer name="&lol2;" src="data/l0.png"/></stack></image>'
    ).encode('utf-8')
    with zipfile.ZipFile(f"{outdir}/hostil_09_xml_entidades_bomba.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", xml_bomb)
        z.writestr("data/l0.png", tiny_png)

    # 10. stack.xml enorme (12 MB)
    with zipfile.ZipFile(f"{outdir}/hostil_10_stack_xml_enorme.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        huge_xml = b"<image w='10' h='10'><!-- " + (b"A" * (12 * 1024 * 1024)) + b" --><stack/></image>"
        z.writestr("stack.xml", huge_xml)

    # 11. src em falta no zip
    with zipfile.ZipFile(f"{outdir}/hostil_11_src_em_falta.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/missing.png'/></stack></image>")

    # 12. src com .. e caminho absoluto
    with zipfile.ZipFile(f"{outdir}/hostil_12_src_ponto_ponto.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("../perigo.png", tiny_png)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='../perigo.png'/></stack></image>")

    # 13. Caminho absoluto
    with zipfile.ZipFile(f"{outdir}/hostil_13_src_absoluto.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("/perigo.png", tiny_png)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='/perigo.png'/></stack></image>")

    # 14. PNG de camada corrompido
    with zipfile.ZipFile(f"{outdir}/hostil_14_png_corrompido.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/l1.png'/></stack></image>")
        z.writestr("data/l1.png", b"\x89PNG\r\n\x1a\nLIXO_CORROMPIDO")

    # 15. PNG com dimensoes declaradas enormes mas so cabecalho
    fake_png = b"\x89PNG\r\n\x1a\n" + struct.pack('>I', 13) + b"IHDR" + struct.pack('>IIBBBBB', 50000, 50000, 8, 6, 0, 0, 0) + b"\x00\x00\x00\x00"
    with zipfile.ZipFile(f"{outdir}/hostil_15_png_dimensoes_falsas.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/l1.png'/></stack></image>")
        z.writestr("data/l1.png", fake_png)

    # 16. 65 ou mais camadas (ex: 66)
    with zipfile.ZipFile(f"{outdir}/hostil_16_66_camadas.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        xml = "<image w='10' h='10'><stack>"
        for i in range(66):
            xml += f"<layer name='L{i}' src='data/l0.png'/>"
        xml += "</stack></image>"
        z.writestr("stack.xml", xml.encode('utf-8'))
        z.writestr("data/l0.png", tiny_png)

    # 17. Soma de memoria acima do teto (ex: 40000 x 40000 com 2 camadas = 12.8 GB > 1 GiB)
    with zipfile.ZipFile(f"{outdir}/hostil_17_memoria_acima_teto.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='40000' h='40000'><stack><layer name='L1' src='data/l0.png'/><layer name='L2' src='data/l0.png'/></stack></image>")
        z.writestr("data/l0.png", tiny_png)

    # 18. Bomba de compressao ZIP (1.6 GiB descomprimidos em zeros num ZIP pequeno)
    with zipfile.ZipFile(f"{outdir}/hostil_18_bomba_compressao.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        # 16 blocos de 100 MB de zeros = 1.6 GiB
        chunk_100mb = b"\x00" * (100 * 1024 * 1024)
        for b in range(16):
            z.writestr(f"dados_{b}.bin", chunk_100mb, compress_type=zipfile.ZIP_DEFLATED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/l0.png'/></stack></image>")
        z.writestr("data/l0.png", tiny_png)

    # 19. Camada com x e y enormes
    with zipfile.ZipFile(f"{outdir}/hostil_19_xy_enormes.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='20' h='20'><stack><layer name='L1' src='data/l0.png' x='2000000000' y='2000000000'/></stack></image>")
        z.writestr("data/l0.png", tiny_png)

    # 20. Opacidade NaN e negativa
    with zipfile.ZipFile(f"{outdir}/hostil_20_opacidade_nan_negativa.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/l0.png' opacity='NaN'/><layer name='L2' src='data/l0.png' opacity='-3.5'/></stack></image>")
        z.writestr("data/l0.png", tiny_png)

    # 21. Composite-op desconhecido
    with zipfile.ZipFile(f"{outdir}/hostil_21_composite_op_desconhecido.ora", "w") as z:
        z.writestr("mimetype", b"image/openraster", compress_type=zipfile.ZIP_STORED)
        z.writestr("stack.xml", b"<image w='10' h='10'><stack><layer name='L1' src='data/l0.png' composite-op='desconhecido:alien'/></stack></image>")
        z.writestr("data/l0.png", tiny_png)

    print(f"21 ficheiros hostis gerados com sucesso em {outdir}")

if __name__ == '__main__':
    dest = sys.argv[1] if len(sys.argv) > 1 else '/tmp/hostil_ora'
    generate_hostiles(dest)
