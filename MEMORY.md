# Memória de trabalho do projeto

## Estado atual

- O Mini Nave K-Bum é um remake mobile de um jogo universitário. O [protótipo inicial](android/README.md) usa Java, Canvas e Gradle para Android em retrato. A tecnologia da versão avançada com elementos 3D segue em avaliação.
- A [referência do original](Original%20Mini%20Nave/README.md) inclui código histórico e a recuperação do lançamento 1.0, de 29/08/2010. Use o [mapa técnico](Original%20Mini%20Nave/MAP.md) para localizar menus, fases, comportamentos de inimigos e persistência.
- O código histórico foi recompilado para Win32 com Visual C++ via Proton Experimental e `lld-link`. O executável recompilado está em `Original Mini Nave/build/`.
- O acervo bruto `OLD - Mini Nave/` e os pacotes locais `Original Mini Nave/execucao/` e `Original Mini Nave/build/` estão ignorados no Git.
- As pendências de levantamento e de decisão técnica estão no [TODO.md](TODO.md).

## Histórico

### 2026-12-09 — Configuração inicial

- Registramos o fluxo de trabalho no [AGENTS.md](AGENTS.md) e criamos a memória, o mapa geral e a lista de pendências.
- Registramos no [README.md](README.md) a história fornecida pelo autor, com acentuação restaurada e ajustes de leitura.
- Conferimos que o repositório inicial continha apenas `AGENTS.md` e `README.md`, ambos vazios. A consulta ao site original ficou pendente após falha de resolução do endereço no ambiente.
- Validamos a codificação UTF-8, os links locais e os espaços em branco nos cinco arquivos de documentação.

### 2026-12-09 — Recuperação do original

- Encontramos o manual, o site arquivado e três cópias idênticas do instalador 1.0. Extraímos 102 arquivos do pacote Clickteam e confirmamos que todos os 69 caminhos de mapas, gráficos e áudio referenciados pelo binário existem. A [triagem do acervo](Original%20Mini%20Nave/documentacao/Acervo.md) documenta as variantes e os projetos de estudo deixados no arquivo bruto.
- Organizamos 28 mapas FMP e 35 imagens do lançamento para estudo. Combinamos o ponto de entrada de `_BRUNO_` com os módulos e projetos Win32 de `_ATUALIZADO_`, preservando os arquivos históricos. A origem mais próxima encontrada ainda apresenta diferenças para o binário lançado, como o carregamento de `vidro.png`.
- Criamos um extrator reproduzível e um inventário de tamanho e SHA-256. Validamos os 102 hashes, a igualdade dos 63 recursos selecionados com o pacote, a recusa de sobrescrita e a regra de exclusão do Git. Wine e Xvfb falharam ao inicializar no ambiente, antes da abertura do jogo. A execução gráfica e a recompilação estão pendentes.

### 2026-12-09 — README e padrão de commits

- Registrei os objetivos e o estado do remake no [README.md](README.md) e acrescentei ao [AGENTS.md](AGENTS.md) a rotina de atualização e o padrão de mensagens de commit em primeira pessoa no passado.
- Conferi que o índice do Git preservou os bytes dos arquivos históricos e deixou de fora o acervo bruto e a pasta de execução.

### 2026-12-09 — Direção mobile do remake

- Registrei a apresentação mais limpa e adaptável a múltiplas resoluções e proporções. A nave deve inclinar visualmente nas manobras laterais, com iluminação e sombras coerentes.
- Registrei as fases 1 a 3 no Sistema Solar e a mudança de fundo para outro sistema na primeira troca de nave. O Sol permanece fixo no cenário, enquanto sua direção aparente em relação à nave varia ao longo da viagem.
- Registrei o uso de partículas para propulsão e estrelas, com paralaxe de velocidades diferentes como hipótese a testar.
- Conferi no código histórico os grupos de fases, a troca de nave e as rotinas de estrelas. Relacionei esses pontos no [mapa geral](MAP.md) e mantive as validações do remake no [TODO.md](TODO.md).

### 2026-12-09 — Contexto para agentes de IA

- Criei o [CONTEXT.md](CONTEXT.md) com a direção e o estado atual do projeto. Registrei no [AGENTS.md](AGENTS.md) quando atualizar o arquivo e como incluí-lo nas tarefas enviadas aos agentes de IA.

### 2026-12-09 — Build Win32 do jogo histórico

- Recompilei as 11 unidades C++ históricas sem alterar as fontes. Usei o Visual C++ 14.40 e o SDK Windows 10.0.22621.0 do disco do Windows, o Proton Experimental da Steam e o `lld-link` do sistema. Usei o SDK SDL do acervo.
- Montei o pacote com o executável novo, 101 arquivos idênticos aos do instalador e uma cópia local de `botaomenuvid.png` chamada `vidro.png`. Conferi que os 68 caminhos de gráficos, mapas e áudio presentes no novo executável existem no pacote.
- Abri o executável distribuído e o recompilado no Proton Experimental 11.0. Conferi menu, tela de controles e entrada da partida nos dois. No build, conferi também a fase 1 com movimento, disparo e pausa, a abertura de um fluxo de áudio no PipeWire e a gravação dos três arquivos de recordes ao sair pelo menu. Registrei o [comando de recompilação](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) e mantive a comparação da campanha nas pendências.
- Atualizei o [CONTEXT.md](CONTEXT.md) com o caminho de execução, os requisitos para refazer o pacote local e o escopo da validação, para que outro agente possa retomar o trabalho.

### 2026-12-10 — Primeiro protótipo Android

- Implementei a adaptação da fase 1 com pilotagem por inclinação, recalibração, tiro automático, pontuação e vidas. Reaproveitei quatro sprites e três FMPs do original sem alterar o diretório histórico.
- Escolhi Java, Android SDK, Canvas e Gradle como base do protótipo em retrato. Registrei os motivos, os critérios de revisão e os pontos de entrada no [mapa](android/MAP.md) e nas [decisões](android/DECISOES.md).
- Instalei o Android Studio, o JDK 21 de build, o SDK e o AVD `MiniNave_API35` em `.android-local/`. O atalho **Mini Nave K-Bum — Android Studio** abre o módulo Android com as ferramentas locais.
- Gerei e verifiquei a assinatura de `app-debug.apk` e executei `lintDebug`. Instalei e abri o APK no emulador API 35 com KVM. Conferi tiro automático sem toque, movimento nos dois eixos, recalibração com inclinação mantida e enquadramento em 1080 × 2340 e 1080 × 1920. Verifiquei que os sete recursos do APK são idênticos aos arquivos originais. Os testes em aparelhos físicos seguem pendentes.

### 2026-12-10 — Android Studio externo

- Removi a instalação do Android Studio de `.android-local/`, o arquivo de instalação baixado e o atalho que abria o IDE local. Conferi que o SDK, o JDK 21, o emulador, o AVD e o APK de teste continuam disponíveis. Atualizei o [README do Android](android/README.md) para abrir o projeto em uma instalação externa.
- Verifiquei a instalação Flatpak `com.google.AndroidStudio`. A pasta externa de SDK indicada está vazia e é gravável pelo usuário no host, mas fica fora do acesso atual do aplicativo. O SDK já instalado continua em `.android-local/sdk/`. A configuração do SDK externo aguarda autorização para a permissão do Flatpak e a cópia dos pacotes.
- Após a autorização, movi o SDK para `/mnt/D_M2_2T/home/mattioli/Android/SDK`, dei ao Flatpak acesso de leitura e escrita à pasta `Android` e configurei o `ANDROID_HOME` do aplicativo e o `sdk.dir` local do projeto. Confirmei pelo sandbox que o SDK é gravável, que o ADB executa e que o SDK Manager lista a plataforma 35, o emulador e a imagem instalada. O Gradle aceitou o novo caminho no build offline de depuração.
- Concedi ao Android Studio Flatpak acesso de leitura e escrita a `/mnt/D_M2_2T/_Projetos`. Conferi no sandbox que o módulo Android está gravável e que o mapa FMP original está legível.
- Tornei autocontida a configuração do JDK 21 local para o Flatpak, registrei o AVD `MiniNave_API35` e recompilei o APK dentro do sandbox. Reusei a chave de depuração anterior para instalar e abrir o jogo no emulador sem apagar os dados do aplicativo.
- Identifiquei o travamento da interface do Android Studio durante a inicialização do Fontconfig. Configurei um arquivo de fontes apenas para o Flatpak, arquivei os bloqueios deixados pelas instâncias encerradas e confirmei que o comando do atalho oficial abriu o assistente inicial. A sincronização gráfica do módulo continua pendente.

### 2026-12-10 — Primeira frota 3D e fases 1 e 2

- Confirmei que o executável do diretório instalado `Mini Nave K-Bum 1.0/` é idêntico ao binário recuperado. Os FMPs e o código indicam Flux, Marco e meteoros nas duas fases, com o primeiro chefe só no fim da fase 2.
- Modelei MiniNave 1, Flux, Marco, o chefe da fase 2 e o meteoro em OBJ/MTL. Mantive a simulação 2D e projetei as malhas com iluminação direcional no Canvas. Redesenhei o ícone com referência à MiniNave 3. O [catálogo](android/MODELOS.md) documenta as malhas e a edição.
- Implementei os menus, a abertura e a transição em hiperespaço e os níveis persistentes de música, efeitos sonoros e gráficos. O nível zero usa imagens fixas. O nível 100 libera o limite de partículas. Usei áudio sintetizado nesta etapa.
- Validei assinatura, lint, menus e os níveis gráficos extremos no emulador. Testei a progressão e a rajada do chefe na simulação Java. Registrei as etapas e os testes físicos pendentes em [PROGRESSO.md](PROGRESSO.md).

### 2026-12-11 — Registro da primeira versão das fases 1 e 2

- Separei a entrega em um commit para o protótipo Android 0.2.0 e outro para a documentação geral. Conferi que os seis mapas FMP já estavam versionados e que o Git ignora o acervo, a instalação Windows, as configurações locais e o APK gerado.

### 2026-12-11 — Abertura do projeto no Android Studio Snap

- Identifiquei o bloqueio da interface do Android Studio 2026.2.3 em `org.jetbrains.skia.FontMgrKt._nDefault`. Configurei o atalho do Snap com um `FONTCONFIG_FILE` exclusivo e reproduzi a abertura de `android/` com essa seleção de fontes.
- Corrigi o caminho do SDK para `/mnt/D_M2_2T/home/mattioli/Android/Sdk` e recoloquei o JDK 21 completo em `.android-local/jdk21/`. O IDE registrou o término bem-sucedido da sincronização do Gradle. Gerei o APK de depuração pelo Gradle em modo offline e verifiquei sua assinatura.
- Comparei a pilha com os diagnósticos locais das outras IDEs JetBrains. Os travamentos registrados do PhpStorm têm pilhas diferentes. A hipótese de uma causa de fontes nas demais IDEs segue sem confirmação.

### 2026-12-11 — Fontes compartilhadas entre IDEs

- Configurei os atalhos Snap do Android Studio, PhpStorm, WebStorm e DataGrip para usar `~/.config/JetBrains/fontconfig/fonts.conf` e o cache `fontconfig-jetbrains`. Conferi os quatro arquivos de atalho e a resolução de fontes no Fontconfig. A abertura de projetos nas três IDEs adicionais ainda precisa ser testada.
- Removi do menu o atalho `PHP Storm (Local)` após confirmar que o executável havia sido removido. Conferi que os quatro favoritos do Zorin usam os atalhos Snap atualizados.
- Validei `:app:assembleDebug` em uma cópia limpa com o Gradle Wrapper 8.13 e o Android Gradle Plugin 8.13.2 e verifiquei a assinatura do APK. As opções de uma tentativa de migração, presentes no `android/gradle.properties` local, ficaram fora do commit porque o build funcionou sem elas.

### 2026-12-11 — Áudio do lançamento e pilotagem selecionável

- Restaurei `audiomenu.ogg`, `mjogo.ogg`, `tiro.wav` e `explode.ogg`, cujo conteúdo é WAV. Os quatro arquivos no APK têm os mesmos hashes do [inventário do instalador](Original%20Mini%20Nave/documentacao/Instalador%201.0.tsv). Removi o som sintetizado do salto e deixei os sons de troca de nave e créditos para seus eventos originais.
- Adicionei **Pilotagem** às configurações de `MainActivity`. `FlightView` traduz joystick flutuante e toque por zonas em velocidade. O modo padrão e a alternativa na falta de sensores são joystick. `TiltInput` continua responsável pela calibração e só registra sensores durante a partida nesse modo.
- Verifiquei lint, assinatura e, por teste instrumentado no Pixel 9 Pro XL virtual, as preferências, o joystick, as zonas de toque, a ativação e a recalibração dos sensores, a troca das faixas e a reprodução dos efeitos. A avaliação da pilotagem e dos volumes em aparelhos físicos ficou no [TODO.md](TODO.md).
- Confirmei que a música ouvida no desktop vinha do Mini Nave que ficou em primeiro plano no Android virtual após o teste. Ao voltar para a tela inicial do emulador, o Android registrou o player em estado pausado. Encerrei a instância do jogo e confirmei que a reprodução parou.
- Registrei em `AGENTS.md` e `CONTEXT.md` que o emulador usado nas validações deve ser encerrado após o último teste. Na conferência posterior, o ADB já estava sem dispositivos conectados.

### 2026-12-11 — Pausa no HUD, hiperespaço, recordes e história

- Coloquei a engrenagem junto às vidas e retirei a barra inferior do voo. O painel de pausa congela o salto ou a partida, abre as configurações, retoma a cena e permite sair para o menu. A pilotagem selecionada é aplicada ao retomar.
- Restaurei o efeito `troca.wav` da rotina histórica `trocaFase()`. O recurso no APK coincide por SHA-256 com o instalador. O som usa o volume de efeitos e acompanha a pausa e a retomada.
- Recuperei os seis nomes e pontuações iniciais de `RECP.KBUM`, `REC.REC` e `RECN.KBUM`, conferidos com o inventário do instalador. O ranking do Android salva até seis resultados no aparelho. Acrescentei a leitura opcional da História ao menu inicial.
- Validei build, lint e assinatura. No emulador, conferi o toque na engrenagem, o congelamento e a retomada da cena e do áudio, a mudança de controle em pausa, o efeito nos dois saltos e a saída. Testei a História, as seis entradas originais, o limite de nome, os empates e a persistência do recorde após reabrir o app. Encerrei o emulador depois da validação.

### 2026-12-11 — Prólogo e desbloqueios da história

- Reescrevi a motivação da tripulação e implementei a fase 0 com 22 asteroides. Reaproveitei a simulação e preservei as 138 e 210 posições originais carregadas dos FMPs das fases 1 e 2. A travessia simulada levou cerca de 21 segundos. Desviando das rochas que cruzam o corredor, foi possível chegar à fase 1 com três vidas.
- Dividi a história em uma introdução e três capítulos, salvos por conclusão de fase em `StoryProgress`. Derrotas e replays não adiantam nem apagam desbloqueios. O menu História exibe apenas os capítulos liberados.
- Adicionei a transmissão do primeiro chefe em `FlightView` e um intervalo de entrada sem combate em `Flight`. Verifiquei em simulação que a fala termina antes do ataque e, por teste no emulador, que pode ser pausada e que o capítulo da fase 2 só aparece após vencer. Também verifiquei a persistência dos capítulos ao reabrir o app e encerrei o emulador após os testes.

### 2026-12-11 — Planejamento do diário de bordo

- Confirmei no `main` original que a MiniNave 2 entra após a fase 3 e a MiniNave 3 após a fase 6. Registrei nas [decisões do Android](android/DECISOES.md#2026-12-11--diário-de-bordo-nas-trocas-de-nave) os dois capítulos planejados. O primeiro conta a adaptação de peças inimigas ao casco humano. O segundo descreve o domínio de materiais e sistemas alienígenas e a transformação da própria identidade da nave.
- Combinei que as entradas serão narradas em primeira pessoa por alguém da tripulação e preservam a leitura opcional e o desbloqueio por conclusão. Registrei a implementação das duas transições no TODO.
- Renomeei o item **História**, o título do catálogo e o aviso de desbloqueio para **Diário de viagem**. Conferi os textos no APK assinado.

### 2026-12-11 — Campanha até a fase 8 e restauração de dados

- Adicionei as fases 3 a 8 e conferi os bytes dos 28 FMPs no APK. Modelei a frota restante e verifiquei as 20 malhas fechadas. A MiniNave 2 entra na fase 4 e a MiniNave 3 na fase 7, com os respectivos capítulos liberados ao concluir as fases 3 e 6.
- Adaptei a perseguição dos chefes das fases 3 a 6 e implementei a ideia de bullet hell para as fases 7 e 8. A fase 7 usa leques direcionados, e a fase 8 alterna aberturas. A campanha termina ao derrotar o chefe da fase 8.
- Adicionei o botão **Reiniciar diário e recordes** às configurações. O diálogo permite cancelar ou repor a introdução e os seis recordes originais, com volume, efeitos e pilotagem preservados.
- Validei em simulação os mapas, a ordem das fases, a derrota dos sete chefes, as trocas de nave, a contagem dos leques e a alternância das aberturas. No emulador, acelerei as ondas e conferi as transições até a vitória, os capítulos, o cancelamento e a persistência da restauração. Encerrei o emulador. A campanha em ritmo normal e a calibragem em aparelhos físicos seguem pendentes.

### 2026-12-11 — Feixes e recarga do laser

- Modelei o ataque da nave branca da fase 3 com 1,35 s de aviso e feixe de 1,05 s em uma faixa fixa. Usei a folha original `Cabeças de Nave.png` na origem dos dois feixes e aproximei a cor do chefe da cerâmica branca do sprite histórico.
- Adicionei o laser central da MiniNave 3. Mantive cinco usos por fase com recargas de 60, 30, 15, 15 e 15 s de voo, controladas por `Flight`. O `LaserButton` mostra usos e recarga. A pausa suspende o tempo e a fase 8 restaura o limite inicial.
- Verifiquei recarga, esquiva, dano e perfuração na simulação. No emulador, testei o aviso de trajetória, o botão por toque e a pausa da recarga. Salvei as capturas em `.android-local/evidencias/laser/` e confirmei o encerramento do emulador. A leitura do aviso e o ritmo de recarga em partidas completas ficaram pendentes no TODO.

### 2026-12-11 — Free Play

- Adicionei o Free Play ao menu inicial com seleção das fases 0 a 8 e invencibilidade opcional. O treino usa a nave da fase selecionada, segue para as fases seguintes e mostra a pontuação no jogo e no resultado. A campanha continua responsável pelo ranking e pelo Diário de viagem.
- Centralizei a visibilidade antecipada em `FREE_PLAY_DURING_DEVELOPMENT` no `MainActivity`. Quando for desligada, o botão depende da conclusão da fase 8, consultada em `StoryProgress`.
- Validei o APK assinado e testei no emulador a seleção de fase, a perda de vidas com e sem invencibilidade, a repetição, a continuidade entre fases e a separação do ranking e do diário. Conferi que a campanha continua liberando capítulos e recordes. Encerrei o emulador após o teste.

### 2026-12-11 — Propulsão e disparos das MiniNaves

- Marquei dois bocais de propulsão em cada OBJ. A MiniNave 1 usa um feixe de mineração central, longo e fino. A MiniNave 2 dispara um tiro de cada lado. A MiniNave 3 tem dois pontos de tiro por lançador e mantém seu laser especial central.
- O gerador grava os pontos nos grupos `propulsao` e `disparo`. `ShipMesh.load()` lê as posições. `Flight.step()` projeta as saídas com a inclinação atual, e `FlightView` desenha os tiros e os jatos. O mapa técnico registra o fluxo.
- Gerei e verifiquei a assinatura do APK de depuração. No Pixel 9 Pro XL, usei o prólogo e o Free Play nas fases 4 e 7 para conferir as salvas de 1, 2 e 4 tiros, as posições com a nave inclinada e os dois jatos nos níveis gráficos 0 e 100. O lint teve zero erros e seis avisos. Encerrei o emulador e confirmei a saída no ADB e no processo. A leitura dos tiros e o desempenho em aparelhos físicos seguem no TODO.

### 2026-12-11 — Segunda etapa do chefe final

- Adicionei a transição do chefe da fase 8 com 50% de vida. `Flight.moveFlagship()` aciona `FinalBossAttack`, que alterna leque aberto e rajadas inclinadas à esquerda e à direita. O escudo protege o chefe durante a abertura e o disparo dos canhões. A janela vulnerável dura 3,8 s.
- Gerei e verifiquei a assinatura do APK de depuração. Validei no Pixel 9 Pro XL pelo Free Play da fase 8, com avanço controlado da simulação. Conferi leque inicial, bloqueio do escudo, avisos com efeitos a 0, canhões, feixes, colisão, recuperação e vitória. Removi o aplicativo temporário de validação e confirmei que o emulador saiu do ADB e encerrou o processo.

### 2026-12-11 — Nave e identidade visual do menu

- As capturas do S23+ mostraram linhas entre os triângulos e placas com oclusão incorreta. Corrigi a prévia do menu com profundidade por pixel e um espaço próprio entre título e botões. Reaproveitei as duas folhas de fonte do lançamento e recriei o acabamento dos botões com gradiente e estado pressionado.
- Gerei o APK e conferi assinatura e lint. No emulador, validei o encaixe da nave, o teste de duas faces cruzadas, os rótulos com acentos, o estado pressionado, as configurações e a entrada no prólogo em 1080 × 2340 e 720 × 1280. Salvei a captura final em `.android-local/evidencias/menu/`. Encerrei o emulador e confirmei a saída no ADB e no processo. A confirmação visual no S23+ segue pendente.

### 2026-12-11 — Profundidade das malhas durante o voo

- As capturas do S23+ nas fases 0, 4 e 7 mostraram as mesmas diagonais e sobreposições na frota e nos asteroides. Reaproveitei o cálculo de profundidade do menu em todas as malhas. O Canvas recebe as camadas compostas de inimigos e jogador, com buffers reutilizados e desenho limitado à região ocupada.
- Validei no emulador a profundidade de faces cruzadas, o preenchimento de arestas compartilhadas, a composição e a limpeza das camadas. Conferi as três MiniNaves, as dez malhas de inimigos e asteroides e os sete chefes, com uma captura da fase 7. O APK teve assinatura verificada, o lint passou e o emulador saiu do ADB e encerrou o processo. A leitura das malhas e o desempenho em ondas densas no S23+ ainda precisam de confirmação.
