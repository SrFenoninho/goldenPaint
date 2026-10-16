# Modelo de entrada do ledger

Ficheiro `analysis/ledger.md`. Uma entrada por facto, com identificador sequencial.

```
## EV-0001
- Alvo: FreshPaint.Model.CX.dll (sha256 <hash completo>)
- Localização: endereço, offset de ficheiro ou token de metadados
- Ferramenta: nome exato da tool REA e parâmetros principais
- Observação: o que se viu, em uma ou duas frases factuais
- Estado: OBSERVADO | INFERIDO | DESCONHECIDO
- Confiança: alta | média | baixa, e porquê
- Saída bruta: work/raw/EV-0001.txt
- Usado em: specs/formats/dds-sticker.md
```

Regras

- `OBSERVADO`: lido diretamente na saída de uma ferramenta.
- `INFERIDO`: deduzido de várias observações. A entrada lista os `EV` de que depende.
- `DESCONHECIDO`: tentou-se e não se chegou a resposta. A entrada diz o que se tentou.
- Uma entrada nunca se apaga. Se estiver errada, cria-se uma nova que a substitui e a antiga passa a `REFUTADO por EV-nnnn`.
