# Pendências do Mini Nave K-Bum

- [x] Levantar o jogo a partir do acervo local, do manual, do site arquivado e do instalador 1.0. O [mapa técnico](Original%20Mini%20Nave/MAP.md) e a [triagem](Original%20Mini%20Nave/documentacao/Acervo.md) registram os resultados.
- [x] Recompilar o código de estudo para Win32, montar os caminhos de execução e abrir o menu e a tela de controles do lançamento e do build recompilado no Proton Experimental. O [README do original](Original%20Mini%20Nave/README.md) registra a solução para `vidro.png`.
- [ ] Comparar a campanha completa do build recompilado com o lançamento 1.0, incluindo transições, áudio e recordes.
- [x] Definir dispositivos móveis como alvo do remake e registrar a [direção visual](README.md#direção-visual).
- [x] Escolher Android em retrato para o primeiro protótipo e implementar a fase 1 com inclinação e disparo automático. A motivação e as alternativas estão nas [decisões](android/DECISOES.md).
- [x] Gerar e verificar o APK de depuração e testar a abertura, os sensores virtuais e o tiro automático no emulador Android 35 em duas proporções de tela.
- [x] Remodelar a base das fases 1 e 2 com menu inicial, hiperespaço, opções persistentes e malhas 3D. Conferir os níveis 0 e 100 no emulador e a progressão e os ataques do chefe na simulação.
- [x] Restaurar o áudio de menu, voo, tiros e explosões do lançamento e oferecer três modos de pilotagem persistentes. Validar reprodução, joystick, zonas de toque e ativação dos sensores no emulador.
- [x] Adicionar pausa no HUD, restaurar o efeito de hiperespaço e disponibilizar os recordes originais e a História no menu inicial. Validar retomada, saída, atualização do ranking e acesso opcional no emulador.
- [x] Montar o prólogo de asteroides, a fala de entrada do primeiro chefe e os desbloqueios de história das fases 0 a 2. Verificar que o menu só apresenta capítulos já conquistados e que eles permanecem ao reabrir o jogo.
- [ ] Testar a inclinação e a calibração em telefones físicos, incluindo dispositivos com diferentes sensores. Comparar a precisão dos dois eixos e o conforto em relação ao joystick e às zonas de toque.
- [ ] Reaproveitar `creditos.ogg` quando a tela de créditos entrar no remake.
- [ ] Medir a renderização das malhas 3D em celulares físicos e reavaliar a engine quando precisarmos de sombras projetadas ou de suporte a outros sistemas.
- [ ] Validar enquadramento, legibilidade do HUD, áreas seguras e precisão dos comandos em telas com resoluções e proporções diferentes. Verificar se o tamanho da tela muda a área útil da partida e como isso afeta a dificuldade.
- [ ] Medir o custo e a leitura visual dos níveis de partículas em aparelhos de capacidades diferentes. Ajustar desempenho e ritmo do hiperespaço com base nos testes.
- [ ] Refinar as vistas e os materiais da [frota das fases 1 e 2](android/MODELOS.md) e calibrar a dificuldade do prólogo e do chefe em partidas reais.
- [ ] Desenhar a fase 3 e prototipar a troca para a MiniNave 2 com a mudança de cenário para o sistema seguinte. Ao concluir a fase, liberar a entrada do [diário de bordo](android/DECISOES.md#2026-12-11--diário-de-bordo-nas-trocas-de-nave) sobre a nave híbrida.
- [ ] Na passagem da fase 6 para a 7, trocar para a MiniNave 3 e liberar a entrada sobre o domínio da tecnologia e dos materiais alienígenas. Modelar as duas versões da MiniNave e as naves e chefes seguintes conforme essas fases entrarem no escopo.
