# Mini Nave K-Bum

Remake mobile de um jogo criado na faculdade. As fontes recuperadas usam C++, SDL 1.2 e OpenGL.

## Objetivos

- Preservar o lançamento original como referência de estudo, com seu código histórico, mapas e documentação.
- Manter a jogabilidade em 2D e usar elementos 3D para dar volume à nave, com inclinação nas manobras laterais e sombras coerentes com a iluminação.
- Fazer uma apresentação mais limpa, com leitura clara da nave e dos elementos da partida em diferentes resoluções e proporções de tela.
- Usar o fundo, a iluminação e as trocas de nave para tornar a progressão da campanha visível.

## Direção visual

Nas fases 1, 2 e 3, o cenário representa o Sistema Solar com liberdade artística. O Sol é a fonte fixa de luz no cenário. Conforme a viagem avança, sua posição aparente muda em relação à nave, alterando a direção da luz e das sombras entre as fases. Na primeira troca de nave, a campanha passa para outro sistema e o fundo muda para marcar a transição.

Partículas representam a propulsão da nave e as estrelas ao fundo. O paralaxe é uma opção para dar profundidade, com camadas de estrelas em velocidades diferentes.

## Estado do projeto

Recuperamos o Mini Nave K-Bum 1.0 a partir do instalador de 2010 e organizamos o material de estudo em [Original Mini Nave](Original%20Mini%20Nave/README.md). A referência histórica também tem um [build Win32 recompilado](Original%20Mini%20Nave/README.md#recompilar-para-windows-x86) para testes no Proton Experimental.

O [protótipo Android](android/README.md) cobre as fases 1 e 2, com pilotagem por joystick, toque ou sensores, tiro automático, menus e uma abertura em hiperespaço. As músicas de menu e voo e os efeitos de tiro e explosão vêm do lançamento 1.0. Os mapas vêm do original e a [frota do remake](android/MODELOS.md) usa malhas 3D editáveis. Java e Canvas continuam como base desta etapa. O [progresso](PROGRESSO.md) e as [pendências](TODO.md) registram a retomada.

## História

Após discussões por interesses militares, Estados Unidos, Rússia, Alemanha e China começam uma nova guerra. Insatisfeitos com os resultados e querendo a destruição total de seus inimigos, lançam bombas nucleares, e o planeta Terra é dizimado do sistema solar conhecido por nós.

Antes da ascensão da guerra, um grupo de grandes pensadores (cientistas, físicos e filósofos) prevê o que está por vir. O grupo constrói uma nave capaz de funcionar com poucos recursos e de converter raios ultravioleta em combustível. A nave seria a escapatória do grupo antes da destruição do planeta.

Alguns anos depois da destruição da Terra, os poucos sobreviventes humanos entram em contato com espécies extraterrestres até então desconhecidas. Os extraterrestres consideram os humanos hostis, inclusive por terem destruído seu próprio planeta por interesses de seus líderes. Assim nasce uma nova guerra, conhecida como K-Bum.

Agora, manter-se vivo torna-se prioridade…

## Referências

- [Site do jogo original](https://mininave.mattioli.dev.br/)
- [Original Mini Nave](Original%20Mini%20Nave/README.md) — recuperação do lançamento 1.0, código histórico, mapas e manual.
- [Contexto atual para agentes de IA](CONTEXT.md)
- [Mapa do projeto](MAP.md)
