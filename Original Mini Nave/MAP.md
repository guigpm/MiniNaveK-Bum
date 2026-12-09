# Mapa técnico do original

O [README.md](README.md) descreve como recuperar o executável distribuído. Os fluxos abaixo vêm do código de estudo, com as diferenças conhecidas registradas na [triagem](documentacao/Acervo.md).

| Fluxo | Onde rastrear |
| --- | --- |
| Inicialização e loop principal | [main_K-Bum.cpp](codigo/main_K-Bum.cpp), função `main`. Lê configuração e recordes, abre uma janela OpenGL de 1024 × 768 ou tela cheia, inicia o áudio, chama `KBUM_CarregaRecursos` e despacha os estados do jogo. |
| Menus e telas | `KBUM_TelaPrincipal`, `KBUM_motraTeclas`, `KBUM_TelaPausa`, `KBUM_TelaOpcoes`, `KBUM_TelaRecordes` e `KBUM_TelaCreditos` em [main_K-Bum.cpp](codigo/main_K-Bum.cpp). O manual confirma acesso por mouse ao menu e pausa com Esc durante a partida. |
| Campanha e controles | `fase1` a `fase8` em [main_K-Bum.cpp](codigo/main_K-Bum.cpp). O jogador se move com setas ou WASD e atira com Espaço. O código agrupa as naves do jogador pelas fases 1–3, 4–6 e 7–8. Os loops concentram tiros, colisões, chefes, pontuação e HUD. |
| Mapas e inimigos | Cada fase chama `SDLMappy::LoadMap` em [SDLMappy.cpp](codigo/SDLMappy.cpp) com seus FMPs em [dados/Fases](dados/Fases). São arquivos Mappy `FORM/FMAP`, com blocos e camadas. [Inimigos_Comportamento.cpp](codigo/Inimigos_Comportamento.cpp) concentra rotinas de movimento e formação por tipo. |
| Renderização e entrada | [chien2d2.cpp](codigo/chien2d2.cpp) expõe a API Chien2D 2. [chien2d2_gl.cpp](codigo/chien2d2_gl.cpp) implementa o backend OpenGL usado pelo jogo e [chien2d2_sdl.cpp](codigo/chien2d2_sdl.cpp) contém o backend SDL. Os sprites e fontes do lançamento estão em [dados/graficos](dados/graficos). |
| Áudio | [chienaudio2.cpp](codigo/chienaudio2.cpp) usa SDL_mixer. A extração reúne as músicas de menu, partida e créditos e os efeitos de tiro, explosão e troca de nave em `execucao/sons`. |
| Configuração e recordes | `CFG.KBUM` guarda a opção de tela cheia. `RECP.KBUM`, `REC.REC` e `RECN.KBUM` guardam pontos, comprimentos e nomes dos seis recordes, respectivamente. [Cripto_FOR_SAVELOAD.cpp](codigo/Cripto_FOR_SAVELOAD.cpp) implementa as rotinas de arquivo e transformação dos nomes. |
| Recompilação Win32 | [compilar_original.py](ferramentas/compilar_original.py) compila as fontes históricas com Visual C++ via Proton Experimental e liga com `lld-link`. Em seguida, reúne o executável e os arquivos do instalador em `build/` e fornece a imagem de menu que a fonte espera sob o nome `graficos/vidro.png`. |

## Dados das fases

As oito fases têm mapas de meteoros e de Flux. Os demais arquivos são específicos dos grupos de inimigos de cada fase.

| Fase | Outros mapas FMP |
| --- | --- |
| 1 e 2 | Marco |
| 3 | Crywolves, Tifiz |
| 4 | Drake |
| 5 | BizoroX, Drake |
| 6 | PurpleReavens |
| 7 | ChaosKnight, PurpleReavens |
| 8 | Axe, ChaosKnight |
