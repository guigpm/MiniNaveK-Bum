# Mapa geral do Mini Nave K-Bum

O repositório está na etapa de definição do remake. O jogo universitário usava C++, SDL 1.2 e OpenGL. O lançamento 1.0 recuperado é a referência para o estudo.

| Arquivo | Onde começar |
| --- | --- |
| [README.md](README.md) | Objetivos, estado atual, história e referência ao jogo original. |
| [AGENTS.md](AGENTS.md) | Instruções de trabalho e atualização da documentação. |
| [MEMORY.md](MEMORY.md) | Estado confirmado, decisões e verificações anteriores. |
| [TODO.md](TODO.md) | Levantamento do original e decisões pendentes sobre o remake. |
| [Original Mini Nave](Original%20Mini%20Nave/README.md) | Instruções para recuperar e abrir o lançamento histórico. |
| [Mapa técnico do original](Original%20Mini%20Nave/MAP.md) | Código de referência, inicialização, menus, fases, dependências e recordes. |
| [Triagem do acervo](Original%20Mini%20Nave/documentacao/Acervo.md) | Origem dos arquivos, diferenças entre versões e critérios de seleção. |

O acervo bruto fica em `OLD - Mini Nave/`, ignorado pelo Git. O ponto de entrada para recuperar os arquivos do lançamento é [extrair_original.py](Original%20Mini%20Nave/ferramentas/extrair_original.py). O executável fica no diretório local `Original Mini Nave/execucao/`, junto aos recursos e dados que espera encontrar. Os pontos de entrada do remake serão registrados aqui conforme forem implementados.
