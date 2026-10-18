---
name: p3d-differential-testing
description: Estratégia de testes para confirmar que a versão Linux se comporta como o Paint 3D sem executar o original, usando vetores de teste da análise, ida e volta de formatos, assets do pacote como fixtures e ficheiros de referência opcionais. Usar nas fases 2 a 6 e no p3d-verifier.
compatibility: opencode
---

# Testes diferenciais

Os binários do Paint 3D não correm em Linux, por isso a comparação com o original faz-se por evidência estática e, quando existir, por ficheiros de referência produzidos noutro sistema.

## Fontes de verdade, por ordem de força

1. Vetores extraídos da análise: constantes, tabelas e resultados de cálculos com `EV`. Cada vetor vira um teste unitário.
2. Assets do pacote como fixtures: stickers DDS, `BrushBump64.png`, `SaturationGradient.png`. Ficam em `tests/golden/`, fora do git.
3. Ficheiros de referência fornecidos à mão (opcional): exportações e capturas feitas numa máquina Windows com o Paint 3D original. Vão para `tests/golden/<tema>/` com uma nota do procedimento.
4. Propriedades matemáticas: invariantes de transformações, normalização, simetria, idempotência.
5. Validadores externos de formatos, quando instalados.

## Tipos de teste

- Unitários do núcleo com vetores: `ctest` sem janela.
- Ida e volta de formatos: ler, escrever, ler, comparar com tolerância declarada na spec.
- Propriedades: geração de entradas aleatórias com semente fixa, para reproduzir falhas.
- UI: arranque com `QT_QPA_PLATFORM=offscreen`, capturas por teste e comparação com tolerância. Só para fluxos descritos numa spec.

## Relatório do verifier

`p3d-verifier` produz, por spec, uma tabela com os critérios de aceitação e o estado de cada um: `passa`, `falha` ou `não testável`. Um critério `não testável` diz o que falta (por exemplo, "sem ficheiro de referência do original"). Falhas ficam ligadas ao teste e à linha da spec.

## Regras

- Nenhum teste depende de ficheiros que não estejam no repositório ou em `tests/golden/`.
- Se o valor esperado vem de saída da implementação, o teste não prova nada. O valor esperado vem sempre de uma spec ou de um ficheiro de referência.
- Divergência entre código e spec corrige-se no código. Divergência entre spec e original volta ao `p3d-analyst` como nova pergunta.
