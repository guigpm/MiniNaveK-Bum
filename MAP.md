# Mapa geral do Mini Nave K-Bum

O remake tem como alvo dispositivos móveis e conta com um primeiro protótipo Android. O lançamento 1.0, feito em C++ com SDL 1.2 e OpenGL, é a referência histórica.

| Arquivo | Onde começar |
| --- | --- |
| [README.md](README.md) | Objetivos, estado atual, história e referência ao jogo original. |
| [CONTEXT.md](CONTEXT.md) | Contexto atual enviado aos agentes de IA junto com cada tarefa. |
| [AGENTS.md](AGENTS.md) | Instruções de trabalho e atualização da documentação. |
| [MEMORY.md](MEMORY.md) | Estado confirmado, decisões e verificações anteriores. |
| [TODO.md](TODO.md) | Levantamento do original e decisões pendentes sobre o remake. |
| [Protótipo Android](android/README.md) | Abertura no Android Studio, emulador, controles e geração do APK. |
| [Mapa do Android](android/MAP.md) | Entrada do aplicativo, pausa, história, recordes, pilotagem, Free Play, áudio, simulação, FMPs, renderização e build. |
| [Decisões do Android](android/DECISOES.md) | Motivos da escolha de Java, Canvas e Gradle e critérios para revisão. |
| [Modelos 3D](android/MODELOS.md) | Malhas editáveis e referências da frota da campanha. |
| [Progresso do remake](PROGRESSO.md) | Entregas, validações e instruções para retomar a frente atual. |
| [Original Mini Nave](Original%20Mini%20Nave/README.md) | Instruções para recuperar e abrir o lançamento histórico. |
| [Build Win32 do original](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) | Recompilação do código histórico e empacotamento dos recursos de execução. |
| [Mapa técnico do original](Original%20Mini%20Nave/MAP.md) | Código de referência, inicialização, menus, fases, dependências e recordes. |
| [Triagem do acervo](Original%20Mini%20Nave/documentacao/Acervo.md) | Origem dos arquivos, diferenças entre versões e critérios de seleção. |

O acervo bruto fica em `OLD - Mini Nave/`, ignorado pelo Git. O ponto de entrada para recuperar os arquivos do lançamento é [extrair_original.py](Original%20Mini%20Nave/ferramentas/extrair_original.py). O executável fica no diretório local `Original Mini Nave/execucao/`, junto aos recursos e dados que espera encontrar. O projeto Android está em `android/` e copia os recursos da pasta histórica durante o build.

## Referências para o remake mobile

| Frente do remake | Onde estudar o original |
| --- | --- |
| Progressão e troca de nave | O `main` em [main_K-Bum.cpp](Original%20Mini%20Nave/codigo/main_K-Bum.cpp) troca para a MiniNave 2 depois da fase 3 e para a MiniNave 3 depois da fase 6. A primeira troca marca a saída do Sistema Solar no remake. Os [rascunhos do diário](android/DECISOES.md#2026-12-11--diário-de-bordo-nas-trocas-de-nave) orientaram os capítulos dessas transições. |
| Nave e campo de estrelas | Em [main_K-Bum.cpp](Original%20Mini%20Nave/codigo/main_K-Bum.cpp), os loops de fase controlam movimento e desenho da nave, e `KBUM_AtualizaEstrelas` e `KBUM_DesenhaEstrelas` tratam do campo estelar. Consulte a [direção visual](README.md#direção-visual) para iluminação, inclinação e partículas propostas. |
| Telas e leitura da partida | O [mapa técnico do original](Original%20Mini%20Nave/MAP.md) aponta a configuração de 1024 × 768, os menus e o HUD. Esses pontos servem de referência ao adaptar enquadramento e interface para telas móveis. |
