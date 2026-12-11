# Mini Nave K-Bum

Remake mobile de um jogo criado na faculdade. As fontes recuperadas usam C++, SDL 1.2 e OpenGL.

## Objetivos

- Preservar o lançamento original como referência de estudo, com seu código histórico, mapas e documentação.
- Manter a jogabilidade em 2D e usar elementos 3D para dar volume à nave, com inclinação nas manobras laterais e sombras coerentes com a iluminação.
- Fazer uma apresentação mais limpa, com leitura clara da nave e dos elementos da partida em diferentes resoluções e proporções de tela.
- Usar o fundo, a iluminação e as trocas de nave para tornar a progressão da campanha visível.
- Contar as trocas de nave em um diário de bordo da tripulação, com entradas desbloqueadas ao concluir as fases correspondentes.

## Direção visual

Nas fases 1, 2 e 3, o cenário representa o Sistema Solar com liberdade artística. O Sol é a fonte fixa de luz no cenário. Conforme a viagem avança, sua posição aparente muda em relação à nave, alterando a direção da luz e das sombras entre as fases. Na primeira troca de nave, a campanha passa para outro sistema e o fundo muda para marcar a transição.

Partículas representam a propulsão da nave e as estrelas ao fundo. O paralaxe é uma opção para dar profundidade, com camadas de estrelas em velocidades diferentes.

## Estado do projeto

Recuperamos o Mini Nave K-Bum 1.0 a partir do instalador de 2010 e organizamos o material de estudo em [Original Mini Nave](Original%20Mini%20Nave/README.md). A referência histórica também tem um [build Win32 recompilado](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) para testes no Proton Experimental.

O [protótipo Android](android/README.md) cobre o prólogo de asteroides (fase 0) e as oito fases da campanha, com pilotagem por joystick, toque ou sensores, tiro automático e pausa com acesso às configurações durante o voo. O menu inicial dá acesso aos seis recordes e ao **Diário de viagem**, que ganha capítulos conforme as fases são concluídas. O **Free Play** permite começar em qualquer fase e ativar a invencibilidade para praticar com pontuação separada do ranking. O menu usa as fontes do lançamento e botões metálicos recriados para toque. A MiniNave animada tem espaço próprio entre o título e os comandos. O menu e o voo usam profundidade por pixel para desenhar as faces das malhas. As músicas de menu e voo e os efeitos de tiro, explosão e hiperespaço vêm do lançamento 1.0. Os 28 mapas das fases 1 a 8 vêm do original e a [frota do remake](android/MODELOS.md) usa malhas 3D editáveis. As trocas de nave acontecem após as fases 3 e 6 e ganham entradas no diário. As três MiniNaves têm dois jatos de propulsão. A MiniNave 1 dispara um feixe de mineração central, a MiniNave 2 dispara de dois canhões e a MiniNave 3 dispara dois tiros de cada lançador. O chefe branco da fase 3 carrega um feixe que atravessa a área de jogo. Com a MiniNave 3, o jogador ganha um laser especial com cinco cargas por fase. As fases 7 e 8 terminam com chefes de bullet hell. Na metade da vida, o chefe final ergue um escudo por intervalos e abre três canhões sob o casco que alternam a direção dos feixes. Java e Canvas continuam como base desta etapa. O [progresso](PROGRESSO.md) e as [pendências](TODO.md) registram a retomada.

## História

A MiniNave K-Bum foi construída para estudar o Sistema Solar. Tinha painéis para recarregar as baterias com luz solar, um laboratório e espaço para uma pequena tripulação. Quando a guerra chegou às plataformas em órbita, a equipe abandonou a missão de pesquisa e usou a nave para resgatar quem conseguiu alcançar a estação de lançamento.

Da Terra vieram pedidos de socorro cada vez mais espaçados. O último era uma lista de pessoas que ainda esperavam por resgate. Ao voltar a antena para lá, a tripulação recebeu apenas ruído. Restava pouca água, e o reservatório do motor não sustentaria uma busca sem destino. A equipe apontou a nave para o último depósito de gelo marcado nas cartas de navegação.

## Referências

- [Site do jogo original](https://mininave.mattioli.dev.br/)
- [Original Mini Nave](Original%20Mini%20Nave/README.md) — recuperação do lançamento 1.0, código histórico, mapas e manual.
- [Contexto atual para agentes de IA](CONTEXT.md)
- [Mapa do projeto](MAP.md)
