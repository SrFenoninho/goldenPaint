#!/usr/bin/env python3
import sys
import os
import zipfile
import xml.etree.ElementTree as ET
import argparse

def validate_ora(path):
    if not os.path.exists(path):
        sys.stderr.write(f"ERRO: Ficheiro inexistente: {path}\n")
        return False

    if os.path.getsize(path) == 0:
        sys.stderr.write("ERRO: Ficheiro vazio\n")
        return False

    if not zipfile.is_zipfile(path):
        sys.stderr.write("ERRO: Ficheiro nao e um arquivo ZIP valido\n")
        return False

    with open(path, "rb") as f:
        raw_head = f.read(60)

    # Verifica deslocamentos no cabecalho inicial
    if raw_head[30:38] != b"mimetype":
        sys.stderr.write(f"ERRO: Entrada mimetype fora do deslocamento 30: {raw_head[30:38]}\n")
        return False
    if raw_head[38:54] != b"image/openraster":
        sys.stderr.write(f"ERRO: Conteudo de mimetype fora do deslocamento 38: {raw_head[38:54]}\n")
        return False

    with zipfile.ZipFile(path, "r") as z:
        infolist = z.infolist()
        if not infolist:
            sys.stderr.write("ERRO: Arquivo ZIP sem entradas\n")
            return False

        # 1. Primeira entrada tem de ser mimetype
        first = infolist[0]
        if first.filename != "mimetype":
            sys.stderr.write(f"ERRO: Primeira entrada nao e mimetype: {first.filename}\n")
            return False

        if first.compress_type != zipfile.ZIP_STORED:
            sys.stderr.write(f"ERRO: Entrada mimetype comprimida (compress_type={first.compress_type})\n")
            return False

        mime_data = z.read("mimetype")
        if mime_data != b"image/openraster":
            sys.stderr.write(f"ERRO: Conteudo de mimetype invalido: {mime_data}\n")
            return False

        # 2. stack.xml
        namelist = z.namelist()
        if "stack.xml" not in namelist:
            sys.stderr.write("ERRO: stack.xml em falta no arquivo\n")
            return False

        try:
            xml_data = z.read("stack.xml")
            root = ET.fromstring(xml_data)
        except Exception as e:
            sys.stderr.write(f"ERRO: stack.xml mal formado: {e}\n")
            return False

        if root.tag != "image":
            sys.stderr.write(f"ERRO: Tag raiz de stack.xml nao e <image>: {root.tag}\n")
            return False

        try:
            w = int(root.attrib.get("w", "0"))
            h = int(root.attrib.get("h", "0"))
            if w <= 0 or h <= 0:
                sys.stderr.write(f"ERRO: Dimensoes invalidas em <image>: w={w}, h={h}\n")
                return False
        except ValueError:
            sys.stderr.write("ERRO: Dimensoes nao numericas em <image>\n")
            return False

        stack_elem = root.find("stack")
        if stack_elem is None:
            sys.stderr.write("ERRO: Elemento <stack> em falta dentro de <image>\n")
            return False

        layers = stack_elem.findall("layer")
        if not layers:
            sys.stderr.write("ERRO: Nenhuma <layer> declarada dentro de <stack>\n")
            return False

        for layer in layers:
            src = layer.attrib.get("src")
            if not src:
                sys.stderr.write("ERRO: <layer> sem atributo obrigatorio src\n")
                return False
            if src not in namelist:
                sys.stderr.write(f"ERRO: Imagem referenciada em src nao existe no ZIP: {src}\n")
                return False

            # Valida assinatura PNG
            png_header = z.read(src)[:8]
            if png_header != b"\x89PNG\r\n\x1a\n":
                sys.stderr.write(f"ERRO: Entrada {src} nao e um PNG valido\n")
                return False

        # 3. mergedimage.png
        if "mergedimage.png" not in namelist:
            sys.stderr.write("ERRO: mergedimage.png em falta no arquivo\n")
            return False
        if z.read("mergedimage.png")[:8] != b"\x89PNG\r\n\x1a\n":
            sys.stderr.write("ERRO: mergedimage.png nao e um PNG valido\n")
            return False

        # 4. Thumbnails/thumbnail.png
        if "Thumbnails/thumbnail.png" not in namelist:
            sys.stderr.write("ERRO: Thumbnails/thumbnail.png em falta no arquivo\n")
            return False
        if z.read("Thumbnails/thumbnail.png")[:8] != b"\x89PNG\r\n\x1a\n":
            sys.stderr.write("ERRO: Thumbnails/thumbnail.png nao e um PNG valido\n")
            return False

    return True

def main():
    parser = argparse.ArgumentParser(description="Validador independente de conformidade OpenRaster")
    parser.add_argument("--input", "-i", required=True, help="Caminho do ficheiro .ora a validar")
    args = parser.parse_args()

    ok = validate_ora(args.input)
    if not ok:
        sys.exit(1)

    print(f"VALIDACAO CONCLUIDA COM SUCESSO: {args.input} esta em total conformidade OpenRaster.")
    sys.exit(0)

if __name__ == "__main__":
    main()
