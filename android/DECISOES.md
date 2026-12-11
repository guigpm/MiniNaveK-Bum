# Decisões do protótipo Android

## 2026-12-10 — Java, Canvas e Gradle

**Status:** adotado para o protótipo.

Usei Java 17 como alvo de compilação, o SDK nativo do Android e Canvas para a renderização. O Android Gradle Plugin 8.7.3 com Gradle Wrapper 8.9 gera um APK de depuração que também pode ser executado pelo Android Studio. O jogo usa o Android 8.0 (API 26) como mínimo e a API 35 para compilar e testar.

A combinação deixa a leitura de sensores, o ciclo de vida e o empacotamento dentro da integração nativa. A simulação em Java mantém as regras de jogo fora da renderização. O JDK 21 executa o Gradle local. O Wrapper 8.9 não é compatível com o JBR 25 que acompanhava a instalação do Android Studio usada na validação.

O porte direto do código com SDL 1.2 exigiria adaptar dependências Win32 antes do primeiro teste de inclinação. Uma engine dedicada, como Godot, continua sendo uma alternativa quando precisarmos de uma nave com malha 3D, iluminação, sombras dinâmicas ou um segundo sistema operacional. O protótipo atual usa sprites 2D e uma inclinação visual.

## 2026-12-10 — Inclinação, tiro e área visível

**Status:** adotado para teste.

O vetor de rotação para jogos usa a fusão de sensores do aparelho e oferece uma orientação estável o bastante para calibrar a posição de jogo. A referência é medida ao abrir, voltar ao aplicativo ou tocar em **Recalibrar**. Usei gravidade e acelerômetro como alternativas quando esse vetor estiver indisponível, e arraste quando o aparelho não oferecer nenhum dos três sensores. O tiro automático mantém o controle da partida nas mãos de quem inclina o telefone, sem exigir um botão de disparo.

Escolhi retrato e um campo de jogo fixo de 360 × 640. Em telas mais altas ou mais largas o campo é centralizado dentro da área segura. Assim, os limites de movimento e a posição relativa dos inimigos continuam comparáveis.

Reavaliar a sensibilidade, o ponto neutro e a área útil após testes em telefones físicos. Validar se as bordas nas diferentes proporções prejudicam a leitura do jogo.

## 2026-12-10 — Reutilização do original

**Status:** adotado para a primeira fase.

Mantive o código histórico no seu diretório. Reaproveitei os sprites da nave, dos inimigos, dos tiros e das bordas de meteoros. Os FMPs da primeira fase fornecem as posições e a ordem das ondas. A lógica mobile adapta os ritmos de entrada e os movimentos dos inimigos à área de jogo em retrato. A versão de teste tem pontuação, vidas e reinício. Campanha completa, áudio e iluminação 3D ficam para os próximos protótipos.

## 2026-12-10 — SDK fora do repositório

**Status:** adotado nesta máquina.

Movi os pacotes existentes para a pasta externa do Android escolhida pelo usuário para reaproveitar o download e permitir atualizações pelo SDK Manager do Android Studio Flatpak. O caminho do SDK entra no build por configuração local, de modo que outras instalações podem usar outro diretório.

O usuário autorizou escrita nas árvores `Android` e `_Projetos`. O acesso à pasta de projetos permite compilar o módulo e ler os recursos ao lado dele, além de abrir futuros projetos na mesma árvore. Se os projetos mudarem de lugar, reavalie as permissões por pasta.

## 2026-12-10 — Malhas 3D na simulação 2D

**Status:** adotado para as fases 1 e 2.

A simulação continua no plano de jogo. Os modelos OBJ/MTL passam por projeção ortográfica e iluminação direcional no Canvas. Isso permite usar o mesmo arquivo editável no jogo e introduzir inclinação e volume sem trocar a base Android agora. O cálculo sombreia as faces pela normal. Sombras projetadas e materiais avançados ficam para a avaliação de uma engine dedicada. Reavaliar com a expansão da frota e com medições em celulares físicos.

As duas fases reutilizam as formações especificadas nos FMPs. A fase 1 termina com as ondas e a fase 2 estreia o chefe com varredura lateral e tiros alternados. O tempo e a velocidade foram ajustados à arena mobile. A [frota](MODELOS.md) registra a origem dos desenhos e o restante do escopo. O ícone evoca a MiniNave 3 sem antecipar sua entrada na campanha.

## 2026-12-10 — Controles de áudio e efeitos

**Status:** adotado para teste.

O menu inicial contém Jogar, Configurar e Sair. Música, efeitos sonoros e o orçamento de partículas são independentes e persistem entre sessões. Os temas e efeitos sintetizados dão uma referência funcional para os controles de volume. O nível gráfico zero usa imagens estáticas de estrelas, hiperespaço e propulsão. Os níveis 1 a 100 variam a quantidade de partículas até o limite definido. Reavaliar os limites depois de medir tempo de quadro em aparelhos mais lentos.

## 2026-12-11 — Fontes do Android Studio Snap

Limitei a busca de fontes apenas no atalho do Android Studio, usando `FONTCONFIG_FILE`. O log do IDE mostrou a interface bloqueada em `FontMgrKt._nDefault`, a mesma pilha descrita pela JetBrains para travamentos no carregamento de fontes no Linux. A configuração por aplicativo evita alterar o cache e as fontes usados pelas outras IDEs. Reavaliar a configuração se uma atualização do IDE ou a correção do cache padrão eliminar o travamento.

Centralizei essa configuração em `~/.config/JetBrains/fontconfig/fonts.conf` para os quatro atalhos Snap da máquina. Cada atalho define `FONTCONFIG_FILE` para seu processo. Isso permite manter um arquivo e um cache compartilhados entre as IDEs, com alcance limitado aos atalhos configurados.

## 2026-12-11 — Pilotagem selecionável e áudio do lançamento

A escolha de pilotagem é salva junto das outras preferências. Joystick é o padrão e também é usado durante a partida se Sensores estiver selecionado e o aparelho não oferecer um sensor compatível. O joystick responde ao deslocamento do primeiro dedo a partir do ponto de toque. Touch usa o tamanho da própria área de jogo para manter as proporções das zonas em diferentes telas. Em ambos os modos, soltar o dedo zera a velocidade aplicada pelo toque. Sensores preserva a calibração do protótipo. A precisão e o conforto dos três modos ainda precisam de validação em telefones físicos.

Restaurei os quatro arquivos usados no menu e no voo das fases atuais, com os mesmos bytes da versão 1.0. O efeito `explode.ogg` original é WAV, então foi empacotado como `explode.wav`. O toque de troca de nave e os créditos têm eventos próprios no original e serão retomados nessas telas. O hiperespaço usa a música de voo.
