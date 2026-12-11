# Contexto atual do Mini Nave K-Bum

Este é o contexto de projeto enviado aos agentes de IA junto com as instruções da tarefa.

## Objetivo e direção

- Fazer um remake mobile do Mini Nave K-Bum, jogo universitário de nave. A jogabilidade continua em 2D, com uma apresentação mais limpa e legível em diferentes resoluções e proporções de tela.
- Usar elementos 3D na apresentação. A nave se inclina nas manobras laterais e recebe iluminação e sombras que acompanham sua orientação.
- Representar o Sistema Solar com liberdade artística nas fases 1 a 3. O Sol fica fixo no cenário, e a direção aparente da luz em relação à nave muda conforme a viagem avança. A primeira troca de nave marca a passagem para outro sistema, com a mudança do fundo.
- Usar partículas para a propulsão e as estrelas. Validar paralaxe com camadas em velocidades diferentes para dar profundidade ao fundo.
- Narrar as trocas de nave em primeira pessoa, como entradas de um diário de bordo da tripulação. Após a fase 3, a MiniNave 2 combina a estrutura humana com peças alienígenas recuperadas que a equipe ainda está aprendendo a usar. Após a fase 6, a MiniNave 3 incorpora materiais e tecnologias que a tripulação já domina. Cada entrada é desbloqueada pela conclusão da fase e só então aparece no **Diário de viagem**. Consulte os [rascunhos do diário](android/DECISOES.md#2026-12-11--diário-de-bordo-nas-trocas-de-nave).

## Estado atual

- As três MiniNaves emitem propulsão pelos dois bocais azuis. A primeira dispara um pulso de mineração longo e fino pelo centro. A segunda dispara um tiro por canhão, e a terceira dispara dois por lançador, além do laser especial central. As saídas do tiro automático e da propulsão são marcadas nas [malhas](android/MODELOS.md).
- O [protótipo Android](android/README.md) usa Java 17, Android SDK, Canvas e Gradle em retrato. A fase 0 é um prólogo com ondas de asteroides. As fases 1 a 8 reaproveitam as posições dos FMPs originais e usam [malhas 3D](android/MODELOS.md) na apresentação. Há três modos de pilotagem persistentes (joystick, toque ou sensores), tiro automático, pausa no HUD, salto em hiperespaço e controles de volume e partículas. O menu inicial dá acesso ao ranking local com os seis recordes originais e ao **Diário de viagem**. O catálogo mostra a introdução e somente os capítulos de fases concluídas. O chefe da fase 2 transmite uma mensagem antes de atacar. O chefe branco da fase 3 trava a mira e avisa antes do supertiro. Os chefes das fases 4 a 6 perseguem a nave, e os das fases 7 e 8 usam padrões de bullet hell. A MiniNave 3 ganha um laser central de cinco usos por fase, com recargas de 60, 30, 15, 15 e 15 segundos de jogo. As configurações permitem restaurar os capítulos e recordes locais aos valores iniciais. O áudio de menu, voo, tiro, explosão e hiperespaço vem do lançamento 1.0. Consulte o [progresso](PROGRESSO.md) para retomar os testes e a produção das próximas naves.
- O menu usa as folhas originais `fonte32.png` e `fonte64.png` no título e nos botões, com acabamento metálico recriado. A prévia da nave ocupa a área entre o título e os botões. MiniNaves, inimigos, chefes e asteroides usam profundidade por pixel no menu e durante o voo.
- O chefe final começa com leques de projéteis e muda de etapa com 50% de vida. Na segunda etapa, o escudo protege a nave durante o aviso e os disparos contínuos de três canhões que alternam os ângulos. Entre as rajadas, o escudo cai e o chefe volta a se mover.
- O SDK nesta máquina está em `/mnt/D_M2_2T/home/mattioli/Android/Sdk`. O JDK 21 completo para o Gradle fica em `.android-local/jdk21/`, ignorada pelo Git. O atalho do Android Studio Snap usa a configuração de fontes compartilhada pelas IDEs JetBrains desta máquina. Abra `android/` no IDE. O comando `./gradlew :app:assembleDebug` gera o APK de teste. Consulte o [guia do Android](android/README.md), o [mapa](android/MAP.md) e as [decisões](android/DECISOES.md).
- O lançamento 1.0 de 2010 foi recuperado. A pasta [Original Mini Nave](Original%20Mini%20Nave/README.md) reúne código histórico em C++, recursos, manual e instruções para extrair e recompilar.
- O executável recompilado está em `Original Mini Nave/build/Mini Nave K-Bum.exe`. Para rodá-lo, use a própria pasta `build` como diretório de trabalho. Se a pasta local estiver ausente, siga o [comando de recompilação](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) com o instalador e o SDK SDL do acervo.
- As fontes históricas ficaram intactas. O build usa os recursos do instalador e inclui `graficos/vidro.png` como cópia da imagem de vidro do menu. No Proton Experimental 11.0, foram conferidos o menu, os controles, o movimento e disparo na fase 1, a pausa, a abertura de um fluxo de áudio e a gravação dos arquivos de recordes. A comparação da campanha completa segue pendente.
- O acervo bruto `OLD - Mini Nave/`, a instalação Windows `Mini Nave K-Bum 1.0/` e os pacotes locais `Original Mini Nave/execucao/` e `Original Mini Nave/build/` são ignorados pelo Git.

- O **Free Play** está visível durante o desenvolvimento e aceita as fases 0 a 8 como ponto de partida, com invencibilidade opcional. A pontuação de treino aparece no HUD e no resultado. Recordes, capítulos e conclusão da campanha são registrados somente em **Jogar**. Quando a liberação de desenvolvimento for desativada, derrotar o chefe da fase 8 na campanha libera o botão.

## Onde retomar o trabalho

- Sempre encerre o emulador Android usado na validação após o último teste e confirme que a instância foi encerrada.
- [AGENTS.md](AGENTS.md) descreve como trabalhar no projeto e registrar mudanças.
- [README.md](README.md) apresenta os objetivos, a direção visual e o estado do projeto.
- [MEMORY.md](MEMORY.md) registra decisões e verificações realizadas.
- [MAP.md](MAP.md) aponta os fluxos do original e as referências para o remake.
- [TODO.md](TODO.md) acompanha as próximas decisões, os protótipos e as validações pendentes.
