#!/usr/bin/env python3
import sys
import zipfile
import xml.etree.ElementTree as ET

def verify_and_read_ora(path):
    with zipfile.ZipFile(path, 'r') as zf:
        infolist = zf.infolist()
        if not infolist:
            raise ValueError("Arquivo ZIP vazio")
        # 1. mimetype
        first = infolist[0]
        if first.filename != 'mimetype':
            print(f"[AVISO] Primeiro ficheiro nao e mimetype: {first.filename}")
        if first.compress_type != zipfile.ZIP_STORED:
            print(f"[AVISO] mimetype comprimido: tipo {first.compress_type}")
        mimetype_content = zf.read('mimetype').decode('ascii', errors='replace').strip()
        if mimetype_content != 'image/openraster':
            print(f"[AVISO] Conteudo de mimetype inesperado: {mimetype_content}")

        # 2. stack.xml
        stack_bytes = zf.read('stack.xml')
        root = ET.fromstring(stack_bytes)
        w = root.get('w')
        h = root.get('h')
        print(f"OpenRaster dimensões: {w}x{h}")

        stack = root.find('stack')
        if stack is None:
            raise ValueError("stack.xml sem elemento <stack>")

        layers = [elem for elem in stack if elem.tag == 'layer']
        # Segundo a especificacao OpenRaster, elementos em <stack> estao ordenados de baixo para cima (bottom-to-top).
        # Para imprimir pela ordem do topo para baixo (top-to-bottom), invertemos a ordem dos elementos do stack.
        print(f"Total de camadas: {len(layers)}")
        print("Camadas (topo para baixo segundo a norma OpenRaster):")
        for i, layer in enumerate(reversed(layers)):
            name = layer.get('name', '')
            src = layer.get('src', '')
            x = layer.get('x', '0')
            y = layer.get('y', '0')
            opacity = layer.get('opacity', '1.0')
            visibility = layer.get('visibility', 'visible')
            comp_op = layer.get('composite-op', 'svg:src-over')
            print(f" [{i}] nome='{name}' src='{src}' pos=({x},{y}) opacidade={opacity} visibilidade={visibility} modo={comp_op}")

        print("Ordem no stack.xml original (primeiro para ultimo no XML):")
        for i, layer in enumerate(layers):
            print(f" XML[{i}]: nome='{layer.get('name', '')}' src='{layer.get('src', '')}'")

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Uso: ora_verify_read.py <ficheiro.ora>")
        sys.exit(1)
    verify_and_read_ora(sys.argv[1])
