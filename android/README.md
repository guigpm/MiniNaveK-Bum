# Mini Nave K-Bum no Android

Campanha em retrato com o prólogo e as fases 1 a 8. **Jogar** começa no hiperespaço e leva ao prólogo, onde é preciso atravessar um campo de asteroides. Os pontos seguem para todas as fases. A MiniNave 1 usa o feixe de mineração, um pulso longo e fino que sai do centro da nave. A MiniNave 2 entra na fase 4 com três vidas e dispara de dois canhões. A MiniNave 3 entra na fase 7 com cinco vidas e dispara dois tiros por lado. As fases 7 e 8 terminam em combates de bullet hell. O chefe final muda de etapa com metade da vida. Três canhões se abrem sob o casco e marcam as trajetórias antes de disparar feixes contínuos. Os ângulos alternam entre um leque aberto e rajadas inclinadas para a esquerda e para a direita. O escudo azul protege o chefe durante o ataque e cai entre as rajadas. O chefe branco da fase 3 marca uma faixa e trava a direção antes de disparar um feixe até a borda inferior. Desvie da faixa enquanto ele carrega. A nave dispara automaticamente. Em **Configurar → Pilotagem**, escolha como mover a nave.

- **Joystick** é o padrão. Toque no campo de jogo para criar o controle naquela posição. Arraste para mover e solte para parar e esconder o joystick.
- **Touch** usa as zonas do campo. Segure os 15% superiores para avançar e os 15% inferiores para recuar. Nos 70% centrais, segure a metade esquerda ou direita para mover para o lado correspondente.
- **Sensores** reage à inclinação do celular. Abaixe a borda esquerda ou direita para mover para aquele lado. Abaixe a borda superior para avançar e levante-a para recuar. Para recalibrar, pause e segure o celular na posição de jogo antes de tocar em **Continuar**. Se o aparelho não tiver sensores compatíveis, a partida usa o joystick.

O título do menu e os rótulos dos botões usam as fontes do lançamento. Os botões recriam o acabamento metálico, com brilho ao tocar ou navegar pelo foco. A MiniNave animada se ajusta ao espaço entre o título e os botões. O mesmo renderizador por profundidade desenha as malhas do jogador, dos inimigos, dos chefes e dos asteroides em voo.

Em **Configurar**, ajuste separadamente a música, os efeitos sonoros e os efeitos gráficos. A versão usa as músicas de menu e voo e os efeitos de tiro, explosão e hiperespaço do Mini Nave K-Bum 1.0. As três naves emitem partículas pelos dois bocais azuis. O nível gráfico **0** usa imagens fixas para as estrelas, os rastros e cada um dos dois jatos. **100** libera o limite de partículas do protótipo. As preferências são salvas no aparelho.

Durante o voo, a **engrenagem** ao lado das vidas abre a pausa. O botão Voltar do Android também pausa. Em **Configurar**, os ajustes valem para a partida em andamento. **Continuar** retoma de onde parou. **Sair da partida** volta ao menu inicial. Na MiniNave 3, o botão circular no canto inferior direito ativa o **laser especial**. O centro mostra quantos usos restam, e o anel indica a recarga. Em cada fase, o primeiro uso fica disponível após 60 segundos de voo. O segundo recarrega em 30 segundos, e cada um dos três últimos em 15 segundos. A pausa congela o contador.

O botão **Recordes** abre o ranking local com os seis resultados do lançamento, de 20.000 a 625 pontos. Ao vencer ou perder uma partida, superar a sexta posição permite registrar um nome de até nove caracteres. O placar é salvo no aparelho. O **Diário de viagem** fica disponível para leitura opcional no menu inicial. Ele começa com a introdução e ganha capítulos ao concluir as fases 0, 1, 2, 3 e 6. O jogo salva os capítulos no aparelho e só mostra o que já foi desbloqueado. Em **Configurar → Reiniciar diário e recordes**, confirme para voltar à introdução e recuperar os seis recordes originais.

### Free Play

Escolha a fase inicial, de 0 a 8, e ative **Modo invencível** se quiser praticar sem perder vidas. O modo usa a nave daquela fase e segue para as fases seguintes. **Jogar de novo** repete a fase inicial e a invencibilidade escolhidas. A pontuação aparece no voo e no resultado. O ranking e os capítulos ficam reservados a **Jogar**.

O botão está visível desde o início durante o desenvolvimento. A condição para torná-lo um desbloqueio é a vitória na fase 8 da campanha, depois de percorrer as nove fases incluindo o prólogo.

## Abrir no Android Studio

1. Abra a pasta `android` dentro do repositório. O módulo `app` copia os recursos da pasta `Original Mini Nave/dados` durante o build.
2. Use o JDK 21 para o Gradle e instale a plataforma Android 35 no SDK Manager. O JDK usado pelo IDE pode ser diferente do usado pelo Gradle.
3. Selecione a configuração `app` e um telefone ou AVD. No emulador, teste a inclinação em **Extended controls → Virtual sensors → Device Pose**. Pause e continue na posição neutra antes de alterar a inclinação do aparelho virtual. [Guia dos controles do emulador](https://developer.android.com/studio/run/emulator-extended-controls)

Nesta máquina, `android/local.properties` usa `/home/mattioli/Android/Sdk`, que resolve para `/mnt/D_M2_2T/home/mattioli/Android/Sdk`. O Gradle do IDE usa o JDK 21 completo em `.android-local/jdk21/`, configurado em `android/.gradle/config.properties`. O repositório usa o Gradle Wrapper 8.13 e o Android Gradle Plugin 8.13.2.

O atalho **Android Studio** do Snap usa `~/.config/JetBrains/fontconfig/fonts.conf`, o mesmo arquivo que os atalhos Snap do PhpStorm, WebStorm e DataGrip. A configuração limita a busca a fontes do sistema e usa um cache próprio para contornar o travamento na abertura de painéis. [Diagnóstico da JetBrains](https://support.jetbrains.com/hc/en-us/articles/40160755645586-IDE-freezes-on-Linux-at-startup-or-on-opening-AI-Assistant-broken-fontconfig-cache)

## Gerar o APK

Execute na pasta `android` com o SDK configurado no Android Studio, em `local.properties` ou na variável `ANDROID_HOME`.

```sh
./gradlew :app:assembleDebug
```

O Gradle grava o APK em `app/build/outputs/apk/debug/app-debug.apk`. Use o botão **Run** no Android Studio ou instale o arquivo com `adb install -r app/build/outputs/apk/debug/app-debug.apk`.

## Validação

O APK de depuração foi instalado no AVD `MiniNave_API35` com KVM. No protótipo inicial, conferi o sensor, a recalibração e o enquadramento em duas proporções de tela. Nesta versão, conferi menus e persistência das opções, hiperespaço nos níveis gráficos 0 e 100, entrada na partida e saída pelo menu. O teste da simulação Java cobriu a transição e a rajada do chefe da fase 2. A assinatura de depuração foi verificada com `apksigner`. O lint sinaliza a escolha provisória de retrato fixo. Dificuldade, áudio e desempenho ainda precisam ser avaliados em aparelhos físicos.

Consulte o [mapa técnico](MAP.md), o [registro de decisões](DECISOES.md) e o [catálogo de modelos](MODELOS.md) para revisar a implementação e os critérios de evolução.
