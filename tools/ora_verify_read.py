#!/usr/bin/env python3
import sys
import zipfile
import xml.etree.ElementTree as ET

# Validador de leitura conforme com a especificacao OpenRaster:
# https://openraster.org/baseline/layer-stack-spec.html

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
        # Segundo a especificacao OpenRaster (https://openraster.org/baseline/layer-stack-spec.html):
        # As camadas em <stack> estao ordenadas do topo para o fundo (top-to-bottom):
        # A primeira camada declarada e a superior (topo), e a ultima e a inferior (fundo).
        print(f"Total de camadas: {len(layers)}")
        print("Camadas (topo para baixo segundo a norma https://openraster.org/baseline/layer-stack-spec.html):")
        for i, layer in enumerate(layers):
            name = layer.get('name', '')
            src = layer.get('src', '')
            x = layer.get('x', '0')
            y = layer.get('y', '0')
            opacity = layer.get('opacity', '1.0')
            visibility = layer.get('visibility', 'visible')
            comp_op = layer.get('composite-op', 'svg:src-over')
            print(f" [{i}] nome='{name}' src='{src}' pos=({x},{y}) opacidade={opacity} visibilidade={visibility} modo={comp_op}")

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Uso: ora_verify_read.py <ficheiro.ora>")
        sys.exit(1)
    verify_and_read_ora(sys.argv[1])
