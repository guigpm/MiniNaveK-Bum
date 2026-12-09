# Mapa geral do Mini Nave K-Bum

O remake tem como alvo dispositivos móveis e está na etapa de definição técnica. O lançamento 1.0, feito em C++ com SDL 1.2 e OpenGL, é a referência histórica.

| Arquivo | Onde começar |
| --- | --- |
| [README.md](README.md) | Objetivos, estado atual, história e referência ao jogo original. |
| [CONTEXT.md](CONTEXT.md) | Contexto atual enviado aos agentes de IA junto com cada tarefa. |
| [AGENTS.md](AGENTS.md) | Instruções de trabalho e atualização da documentação. |
| [MEMORY.md](MEMORY.md) | Estado confirmado, decisões e verificações anteriores. |
| [TODO.md](TODO.md) | Levantamento do original e decisões pendentes sobre o remake. |
| [Original Mini Nave](Original%20Mini%20Nave/README.md) | Instruções para recuperar e abrir o lançamento histórico. |
| [Build Win32 do original](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) | Recompilação do código histórico e empacotamento dos recursos de execução. |
| [Mapa técnico do original](Original%20Mini%20Nave/MAP.md) | Código de referência, inicialização, menus, fases, dependências e recordes. |
| [Triagem do acervo](Original%20Mini%20Nave/documentacao/Acervo.md) | Origem dos arquivos, diferenças entre versões e critérios de seleção. |

O acervo bruto fica em `OLD - Mini Nave/`, ignorado pelo Git. O ponto de entrada para recuperar os arquivos do lançamento é [extrair_original.py](Original%20Mini%20Nave/ferramentas/extrair_original.py). O executável fica no diretório local `Original Mini Nave/execucao/`, junto aos recursos e dados que espera encontrar. Os pontos de entrada do remake serão registrados aqui conforme forem implementados.

## Referências para o remake mobile

| Frente do remake | Onde estudar o original |
| --- | --- |
| Progressão e troca de nave | O `main` em [main_K-Bum.cpp](Original%20Mini%20Nave/codigo/main_K-Bum.cpp) organiza a campanha nos grupos 1–3, 4–6 e 7–8. O primeiro grupo orienta o trecho no Sistema Solar e a transição após a fase 3. |
| Nave e campo de estrelas | Em [main_K-Bum.cpp](Original%20Mini%20Nave/codigo/main_K-Bum.cpp), os loops de fase controlam movimento e desenho da nave, e `KBUM_AtualizaEstrelas` e `KBUM_DesenhaEstrelas` tratam do campo estelar. Consulte a [direção visual](README.md#direção-visual) para iluminação, inclinação e partículas propostas. |
| Telas e leitura da partida | O [mapa técnico do original](Original%20Mini%20Nave/MAP.md) aponta a configuração de 1024 × 768, os menus e o HUD. Esses pontos servem de referência ao adaptar enquadramento e interface para telas móveis. |
