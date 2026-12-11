# Pendências do Mini Nave K-Bum

- [x] Levantar o jogo a partir do acervo local, do manual, do site arquivado e do instalador 1.0. O [mapa técnico](Original%20Mini%20Nave/MAP.md) e a [triagem](Original%20Mini%20Nave/documentacao/Acervo.md) registram os resultados.
- [x] Recompilar o código de estudo para Win32, montar os caminhos de execução e abrir o menu e a tela de controles do lançamento e do build recompilado no Proton Experimental. O [README do original](Original%20Mini%20Nave/README.md) registra a solução para `vidro.png`.
- [ ] Comparar a campanha completa do build recompilado com o lançamento 1.0, incluindo transições, áudio e recordes.
- [x] Definir dispositivos móveis como alvo do remake e registrar a [direção visual](README.md#direção-visual).
- [x] Escolher Android em retrato para o primeiro protótipo e implementar a fase 1 com inclinação e disparo automático. A motivação e as alternativas estão nas [decisões](android/DECISOES.md).
- [x] Gerar e verificar o APK de depuração e testar a abertura, os sensores virtuais e o tiro automático no emulador Android 35 em duas proporções de tela.
- [x] Remodelar a base das fases 1 e 2 com menu inicial, hiperespaço, opções persistentes e malhas 3D. Conferir os níveis 0 e 100 no emulador e a progressão e os ataques do chefe na simulação.
- [ ] Testar a inclinação e a calibração em telefones físicos, incluindo dispositivos com diferentes sensores. Comparar a precisão dos dois eixos e a sensibilidade ao jogar segurando o aparelho.
- [ ] Medir a renderização das malhas 3D em celulares físicos e reavaliar a engine quando precisarmos de sombras projetadas ou de suporte a outros sistemas.
- [ ] Validar enquadramento, legibilidade do HUD, áreas seguras e precisão dos comandos em telas com resoluções e proporções diferentes. Verificar se o tamanho da tela muda a área útil da partida e como isso afeta a dificuldade.
- [ ] Medir o custo e a leitura visual dos níveis de partículas em aparelhos de capacidades diferentes. Ajustar desempenho e ritmo do hiperespaço com base nos testes.
- [ ] Refinar as vistas e os materiais da [frota das fases 1 e 2](android/MODELOS.md) e calibrar a dificuldade do chefe em partidas reais.
- [ ] Desenhar a fase 3 e prototipar a troca de nave com a mudança de cenário para o sistema seguinte. Modelar MiniNave 2, MiniNave 3 e as naves e chefes seguintes quando essas fases entrarem no escopo.
