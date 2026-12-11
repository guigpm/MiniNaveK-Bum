# Mapa técnico do protótipo Android

| Fluxo | Onde começa e onde se resolve |
| --- | --- |
| Build e empacotamento | O [build do app](app/build.gradle) usa o Android Gradle Plugin. A tarefa `copyPrototypeAssets` copia dois sprites e os seis FMPs das fases 1 e 2 de [dados originais](../Original%20Mini%20Nave/dados). As novas malhas, texturas fixas e amostras de áudio entram como recursos do módulo. |
| Entrada, menus e configurações | O [manifesto](app/src/main/AndroidManifest.xml) abre [MainActivity](app/src/main/java/br/dev/mattioli/mininave/MainActivity.java). A atividade tem menu, opções e barra durante o voo, aplica áreas seguras e salva os níveis com `SharedPreferences`. Ao sair do primeiro plano, pausa sensores, simulação e áudio. |
| Abertura e transição | [FlightView](app/src/main/java/br/dev/mattioli/mininave/FlightView.java) controla as cenas de menu, hiperespaço, voo e resultado. O salto acontece ao jogar e entre as fases 1 e 2. |
| Controle e calibração | [TiltInput](app/src/main/java/br/dev/mattioli/mininave/TiltInput.java) lê o vetor de rotação para jogos, a gravidade ou o acelerômetro. A inclinação relativa ao ponto neutro, com zona morta e suavização, vira velocidade nos dois eixos. [FlightView](app/src/main/java/br/dev/mattioli/mininave/FlightView.java) permite arraste quando os sensores estão indisponíveis. |
| Ondas e mapas | [StageMap](app/src/main/java/br/dev/mattioli/mininave/StageMap.java) lê `MPHD` e `BODY` dos FMPs de Flux, Marco e meteoros das duas fases. As células de baixo para cima determinam a ordem de entrada, o tipo de inimigo e a coluna. |
| Jogabilidade e chefe | [Flight](app/src/main/java/br/dev/mattioli/mininave/Flight.java) é a simulação 2D. Dispara automaticamente, conserva vidas e pontos entre fases e controla perseguição de Flux e formação de Marco. O chefe só aparece ao fim das ondas da fase 2 e alterna tiros entre os canhões. |
| Frota e iluminação | [ShipMesh](app/src/main/java/br/dev/mattioli/mininave/ShipMesh.java) lê OBJ/MTL, projeta as malhas com câmera ortográfica e sombreia as faces pela direção do Sol. O [catálogo de modelos](MODELOS.md) liga cada malha à sua referência original. |
| Efeitos de 0 a 100 | [FlightView](app/src/main/java/br/dev/mattioli/mininave/FlightView.java) ajusta os orçamentos de estrelas e propulsão. No zero, estrelas, rastros de hiperespaço e propulsão usam imagens fixas. Em 100, o limite é de 104 estrelas ou rastros e 18 partículas de propulsão. |
| Áudio | [GameAudio](app/src/main/java/br/dev/mattioli/mininave/GameAudio.java) alterna os temas de menu e voo, aplica o volume de música no MediaPlayer e o de efeitos no SoundPool. O [gerador](ferramentas/gerar_recursos.py) cria os temas e os efeitos sintetizados. |

O [registro de decisões](DECISOES.md) reúne as escolhas provisórias e os critérios para revisá-las.
