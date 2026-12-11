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

Restaurei os quatro arquivos usados no menu e no voo das fases atuais, com os mesmos bytes da versão 1.0. O efeito `explode.ogg` original é WAV, então foi empacotado como `explode.wav`. Inicialmente, o hiperespaço usava apenas a música de voo. A revisão do fluxo de transição na etapa seguinte recuperou o efeito original.

## 2026-12-11 — Pausa, hiperespaço, recordes e história

A engrenagem usa o HUD como referência para se manter ao lado das vidas em telas de proporções diferentes. O menu de pausa congela a cena e compartilha a tela de configurações do menu inicial. Isso permite trocar a pilotagem durante uma partida. A retomada recalibra a inclinação e Sair da partida encerra o voo e volta ao menu.

O original dispara `troca.wav` em `trocaFase()`, inclusive ao entrar nas fases 1 e 2 com a mesma nave. O remake toca os bytes originais em cada salto pelo MediaPlayer, no volume de efeitos. A amostra dura cerca de 7,4 segundos e pode terminar depois da animação. A pausa guarda a posição de reprodução e sair da partida libera o efeito.

O placar começa com os nomes e pontos recuperados dos três arquivos do instalador 1.0. Mantive seis posições e a exigência de superar a última. Em um empate nas posições superiores, a entrada mais antiga fica à frente. Salvei os dados no armazenamento local do Android. O nome aceita até nove caracteres visíveis, como na entrada original. A História usa o texto narrativo do README e é aberta por escolha no menu inicial.

## 2026-12-11 — Prólogo e capítulos desbloqueáveis

Comecei a campanha na fase 0. As oito ondas de asteroides e as duas rochas que cruzam obliquamente o corredor foram montadas em `StageMap.prologue()`, aproveitando colisões, tiro automático e as malhas existentes. A fase termina quando o campo fica livre, após destruir ou deixar passar as rochas. Vidas e pontos seguem para as fases seguintes.

Troquei a exposição integral da história por uma introdução opcional e três capítulos. A tripulação tem de encontrar água e propelente após perder contato com a Terra. Cada conclusão de fase libera a parte correspondente, e o catálogo só mostra o texto e os títulos já disponíveis. O desbloqueio é local e permanece ao perder ou abandonar uma nova partida.

Coloquei a fala do chefe em uma transmissão legendada ao entrar na fase 2 após as ondas regulares. O combate fica suspenso por 5,5 segundos enquanto ele entra. A pausa do jogador congela esse intervalo e os disparos começam após a fala.

## 2026-12-11 — Diário de bordo nas trocas de nave

Os capítulos das duas trocas serão entradas de diário de bordo escritas por alguém da tripulação, em primeira pessoa. Os rascunhos guiam a escrita quando as fases entrarem no remake. Cada entrada será liberada pela conclusão da fase correspondente e ficará disponível para leitura opcional no **Diário de viagem**. Até lá, o título e o texto ficam ocultos, como nos capítulos já implementados.

**Após a fase 3, antes da fase 4** — A MiniNave 2 reúne a estrutura humana e peças recuperadas das naves inimigas. A mudança coincide com a saída do Sistema Solar, prevista para a primeira troca de nave.

> As últimas patrulhas vieram mais bem equipadas. Para sobreviver à próxima, precisamos reforçar o casco com o que temos a bordo. Nossa oficina só consegue moldar algumas ligas, então recolhemos peças das naves destruídas e as adaptamos à nossa estrutura. A MiniNave agora carrega tecnologia dos dois lados. Ainda estamos descobrindo para que servem algumas das peças que nos mantêm vivos.

**Após a fase 6, antes da fase 7** — A MiniNave 3 resulta do domínio da tecnologia recuperada. O casco e os sistemas passam a rivalizar com os das naves inimigas.

> Finalmente aprendemos a trabalhar com os materiais que recuperamos. Eles eram desconhecidos na Terra e em todas as expedições registradas. Agora entendemos por que algumas daquelas naves suportavam tantos impactos. Aprendemos a reproduzir essa resistência e a usar os sistemas com a mesma potência. Olhando para o que construímos, só a tripulação ainda é inteiramente humana.

O `main` do [código original](../Original%20Mini%20Nave/codigo/main_K-Bum.cpp) confirma os trechos com a MiniNave 1 nas fases 1 a 3, a MiniNave 2 nas fases 4 a 6 e a MiniNave 3 nas fases 7 e 8.

## 2026-12-11 — Campanha completa e restauração local

Reaproveitei os 28 FMPs para preservar a posição e a ordem das ondas. Modelei a frota restante e adaptei as trajetórias de cada esquadrão a partir do código de referência. A MiniNave 2 e a MiniNave 3 entram nas fases 4 e 7 com três e cinco vidas, como no original, e mantêm os pontos acumulados. Adaptei o dano à cadência automática do Android.

Mantive a rajada lateral da fase 2. Os chefes das fases 3 a 6 seguem o comportamento de perseguição do original, com intervalos de recuo. As fases 7 e 8 realizam a proposta de bullet hell que não chegou ao lançamento. Na 7, o chefe mira leques de cinco projéteis. Na 8, ele varre o campo e alterna duas posições de abertura. A dificuldade dos combates ainda precisa de sessões prolongadas em aparelho físico.

As entradas do Diário de viagem sobre as naves novas são liberadas pela conclusão das fases 3 e 6. Em Configurar, **Reiniciar diário e recordes** pede confirmação e repõe a introdução e os seis recordes originais. Volume, efeitos e pilotagem são preferências independentes.

## 2026-12-11 — Supertiro e laser da MiniNave 3

O chefe branco da fase 3 acompanha o deslocamento lateral do jogador até travar a mira. Marca a faixa por 1,35 s e dispara por 1,05 s até o fim da área de jogo. A faixa tem largura fixa, e cada disparo tira no máximo uma vida. A mira fixa deixa tempo para sair da trajetória.

O laser da MiniNave 3 parte do centro e atravessa alvos alinhados acima da nave. A primeira carga leva 60 s a partir do voo, a segunda 30 s e as três restantes 15 s cada. O próximo intervalo começa no instante do disparo. A fase seguinte repõe as cinco cargas e volta ao intervalo inicial. Pausa, segundo plano e hiperespaço mantêm a recarga congelada. O botão mostra os usos restantes, o tempo e o progresso no anel. Enquanto carrega, a área do botão aceita os toques de pilotagem.

Usei os quadros de `Cabeças de Nave.png`, do acervo original, para a descarga na origem de ambos os feixes. O corpo e a sinalização da trajetória são desenhados no Canvas e aparecem em qualquer nível de efeitos.

## 2026-12-11 — Free Play

Usei o mesmo voo da campanha para praticar da fase escolhida até a fase 8. A seleção começa pelo prólogo e pela invencibilidade desligada. Repetir a partida mantém as escolhas da tentativa anterior. A invencibilidade impede perder vidas e mantém o movimento dos inimigos, o tiro e a pontuação.

A pontuação de treino é apresentada no HUD e no resultado. A campanha é a fonte dos recordes locais e da conclusão registrada no Diário de viagem. Assim, praticar diretamente na última fase não antecipa um capítulo nem o desbloqueio do próprio Free Play.

A liberação de desenvolvimento está centralizada em `FREE_PLAY_DURING_DEVELOPMENT`, em `MainActivity`. Ao desligá-la, o botão aparece apenas após a vitória na fase 8 da campanha. Reaproveitei a última fase concluída, que já existe no armazenamento do Diário, para reconhecer as vitórias de instalações existentes.

## 2026-12-11 — Propulsão e tiro automático da frota

Marquei as saídas de propulsão e de tiro nos OBJs para que acompanhem a inclinação da nave e possam ser ajustadas junto com a geometria. Mantive o orçamento total de 18 partículas e distribuí esse limite entre os dois bocais. No nível gráfico 0, cada bocal usa uma imagem fixa.

O feixe de mineração do prólogo é o disparo automático da MiniNave 1. Ele aparece como um pulso longo e fino, com uma colisão que acompanha seu comprimento. A MiniNave 2 lança dois projéteis. A MiniNave 3 ganhou duas saídas em cada ponta de lançador e lança quatro projéteis. Usei um ponto de dano por projétil para preservar o dano máximo de cada salva e mantive o laser especial central independente.

## 2026-12-11 — Segunda etapa do chefe final

Mantive os leques de projéteis até a metade da vida do chefe. A segunda etapa começa com uma abertura de 0,9 s. Em seguida, cada ciclo tem 1,4 s de aviso com canhões se abrindo sob o casco, 1,6 s de feixes contínuos e 3,8 s de recuperação. O escudo bloqueia o tiro automático e o laser especial durante o aviso e a rajada. A recuperação devolve a oportunidade de atacar.

Os três canhões alternam um leque aberto e duas inclinações laterais. Travei a nave durante o aviso e o disparo para que a linha mostrada indique a ameaça até o fim da rajada. A sobreposição contínua de leques novos e lasers deixaria menos espaço para ler as linhas num telefone, então apenas os projéteis que já estavam na arena continuam após a transição. Os tempos e ângulos podem mudar após testes em ritmo normal em aparelhos físicos.

## 2026-12-11 — Prévia da nave e aparência do menu

A ordenação pela profundidade média de cada triângulo deixava pedaços de placas e do casco visíveis fora de ordem quando o modelo girava. A prévia ampliada usa a mesma malha e iluminação com profundidade por pixel numa imagem de resolução limitada, desenhada a cerca de 30 quadros por segundo. A simulação e o desenho das malhas durante o voo seguem no fluxo existente. A prévia usa um espaço próprio no layout e cabe entre o título e os botões mesmo quando o menu precisa rolar.

Usei os glifos de `fonte64.png` no título e de `fonte32.png` nos botões. Recriei o gradiente metálico, as bordas e o brilho ao tocar ou focar com componentes nativos e dimensões adequadas ao telefone. Os rótulos ficam disponíveis aos serviços de acessibilidade e o texto longo dos painéis continua com a fonte do sistema.

## 2026-12-11 — Profundidade compartilhada em todas as malhas

As capturas do S23+ nas fases 0, 4 e 7 mostram que as emendas e a sobreposição de faces também ocorrem em voo. Generalizei o renderizador da prévia e substituí a ordenação de triângulos por uma comparação de profundidade em cada pixel. Triângulos adjacentes compartilham uma tolerância de borda para evitar fendas.

Em voo, as camadas de inimigos e de jogador usam duas amostras por unidade da arena em cada eixo e buffers reutilizados. Cada malha tem oclusão interna própria. Entre malhas, a composição segue a ordem de desenho da cena para preservar a sobreposição esperada em 2D e manter os efeitos nas camadas atuais. A cópia para o Canvas fica limitada à área ocupada. Essa abordagem reaproveita a projeção e a iluminação existentes. A medição em celular físico orientará a resolução do buffer ou uma migração para GPU se o custo em formações densas exigir.
