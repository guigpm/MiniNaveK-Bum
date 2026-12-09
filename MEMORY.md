# Memória de trabalho do projeto

## Estado atual

- O Mini Nave K-Bum é um remake mobile de um jogo universitário. A jogabilidade será 2D com elementos 3D na apresentação. A tecnologia, os sistemas operacionais iniciais e a orientação de tela estão em aberto.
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
