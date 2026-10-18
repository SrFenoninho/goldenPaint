# Catálogo de capturas de ecrã do Paint 3D (2D)

Este documento especifica o catálogo de capturas recolhidas no Windows com a aplicação original Paint 3D e o seu estado real de receção.

> **Regra de protocolo clean-room:**
> As imagens capturadas são assets da Microsoft e **nunca entram no repositório git**. Ficam guardadas localmente em `$P3D_GOLDEN/capturas/` (fora do controlo de versões).
> O papel lead analisa essas imagens e escreve especificações em `specs/ui/*.md` em prosa e medidas (posicionamentos, espaçamentos, cores em hexadecimal, tamanhos de letra e fluxos de estado). O builder só consulta essas especificações escritas em prosa, nunca as imagens originais.

---

## 1. Estado da receção e conferência de ficheiros

O conjunto de capturas foi recebido e está **fechado**. Não serão recolhidas mais imagens nem traços no Windows.
Os 16 ficheiros recebidos em `$P3D_GOLDEN/capturas/` foram verificados contra `SHA256SUMS.txt` com todas as somas coincidentes.

| Elemento previsto | Ficheiro recebido | Presente | Resolução / Estado | Impacto no produto |
| --- | --- | --- | --- | --- |
| Janela inicial | `01-janela-inicial.png` | Sim | 1917 por 1030 px | Base de medidas para proporções |
| Menu principal | `02-menu-arquivo.png` | Sim | 1920 por 1026 px | Documentado em `specs/ui/menu-ficheiro-e-dialogos.md` |
| Diálogo abrir | `03-dialogo-abrir.png` | Sim | 1920 por 1025 px | Documentado em `specs/ui/menu-ficheiro-e-dialogos.md` |
| Diálogo guardar | `04-dialogo-guardar.png` | Sim | 1920 por 1016 px | Documentado em `specs/ui/menu-ficheiro-e-dialogos.md` |
| Menu guardar como | `04-menu-guardar-como.png` | Sim | 1920 por 1022 px | Adicional recebido; opções de formato |
| Painel de arte | `05-painel-arte.png` | Sim | 1917 por 1030 px | Idêntico ao ficheiro 01 |
| Menu de materiais | `05b-material-dropdown.png` | Sim | 1920 por 1022 px | Adicional recebido; acabamentos de textura |
| Paleta de cores | `06-paleta-cores.png` | Sim | 1920 por 1030 px | Idêntico ao ficheiro 07 |
| Seletor HSV | `07-seletor-cor-hsv.png` | Sim | 1920 por 1030 px | Documentado em `specs/ui/seletor-cor.md` |
| Formas 2D | `08-painel-formas-2d.png` | Sim | 1024 por 549 px | Janela reduzida; proporções mantidas |
| Adesivos | `09-painel-stickers.png` | Sim | 1920 por 1026 px | Documentado em `specs/ui/painel-autocolantes.md` |
| Painel de texto | `10-painel-texto.png` | Sim | 1920 por 1030 px | Documentado em `specs/ui/painel-texto.md` |
| Efeitos | `11-painel-efeitos.png` | Sim | 1911 por 1022 px | Documentado em `specs/ui/painel-efeitos.md` |
| Painel de tela | `12-painel-tela.png` | Sim | 1920 por 1023 px | Documentado em `specs/ui/painel-tela.md` |
| Seleção de caixa | `13-selecao-retangular.png` | Sim | 1920 por 1029 px | Documentado em `specs/ui/selecao-e-recorte.md` |
| Seleção por laço | `14-selecao-livre.png` | Não | Em falta | Não bloqueia; deriva da seleção de caixa no M3 |
| Seleção mágica etapa 1 | `15-selecao-magica-etapa1.png` | Não | Em falta | Não bloqueia; M3 posterior |
| Seleção mágica etapa 2 | `16-selecao-magica-etapa2.png` | Não | Em falta | Não bloqueia; M3 posterior |
| Recorte de tela | `17-recorte-tela.png` | Sim | 1920 por 1027 px | Documentado em `specs/ui/selecao-e-recorte.md` |
| Histórico | `18-historico-desfazer.png` | Não | Em falta | Não bloqueia; atalhos e botões cobrem o M1 |
| Traços padronizados | `traco-01` a `traco-10` | Não | Em falta | Não bloqueiam M1 nem M2; fidelidade visual dos pincéis a afinar no M3 |

---

## 2. Decisão sobre os elementos em falta

1. **Traços de teste dos pincéis:** não bloqueiam M1 nem M2 (o M1 usa apenas pincel simples com traço sólido e borracha). No M3, o comportamento visual de cada pincel será construído por aproximação à vista, respeitando as gamas de espessura e opacidade do painel. A fidelidade visual fina fica marcada como "a afinar".
2. **Seleção livre e seleção mágica (14, 15, 16):** pertencem ao M3. O layout geral do painel lateral de seleção fica padronizado a partir da captura 13.
3. **Deslizador de histórico (18):** o M1 opera através dos comandos de teclado (Ctrl+Z, Ctrl+Y) e dos botões rápidos do cabeçalho.
