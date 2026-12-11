# Progresso do remake

## 2026-12-10 — Fases 1 e 2

- Escopo atual: menu inicial, configurações de volume e efeitos, abertura em hiperespaço e primeira leva de modelos 3D com base nas fases 1 e 2.
- Referências: instalação Windows em `Mini Nave K-Bum 1.0/`, capturas do usuário e fontes em `Original Mini Nave/codigo/`.
- O executável instalado coincide por SHA-256 com o 1.0 recuperado. As fases 1 e 2 usam Flux, Marco e meteoros. A fase 1 termina após as ondas. O primeiro chefe está na fase 2 e alterna seis tiros entre dois canhões durante a varredura lateral.
- A primeira frota está em `android/app/src/main/assets/modelos/`. O mesmo OBJ/MTL entra no APK e pode ser importado em um editor 3D. A MiniNave 3 orientou o novo ícone. Os modelos da MiniNave 2, MiniNave 3 e da frota das fases seguintes entram em outra etapa.
- Implementados menu, controles persistentes de música, efeitos sonoros e quantidade de partículas, imagens estáticas no nível zero, hiperespaço e progressão para a fase 2. O áudio do protótipo foi sintetizado para o remake.
- Validei o APK assinado de depuração no emulador API 35. Conferi menus, ajuste e persistência dos três níveis, abertura em hiperespaço com 0% e 100%, entrada na fase 1 e saída pelo menu. As capturas locais estão em `.android-local/evidencias/remodel/`.
- Validei as cinco malhas com índices válidos, faces sem degeneração e arestas fechadas. Na simulação, conferi as 138 e 210 entradas dos FMPs, a fase 1 sem chefe, os pontos e vidas preservados para a fase 2, os seis disparos alternados e o encerramento após derrotar o chefe.
- Retomada: jogar as fases completas em um celular para ajustar a dificuldade, o áudio e os limites de partículas. Começar a fase 3 pela MiniNave 2 e pela definição da transição de cenário depois desse teste.

## 2026-12-11 — Áudio original e modos de pilotagem

- Restaurei as músicas originais de menu e voo e os efeitos de tiro e explosão. Mantive os níveis de volume independentes.
- Adicionei Joystick flutuante como padrão, Touch com quatro zonas e Sensores com recalibração. O modo escolhido é salvo em Configurar.
- No emulador Pixel 9 Pro XL, verifiquei as preferências, a origem e a liberação do joystick, as quatro direções do Touch, a ativação e a recalibração de Sensores e a reprodução dos quatro recursos de áudio. Falta testar a ergonomia e os sensores em um celular físico.

## 2026-12-11 — Pausa, hiperespaço e menu inicial

- O HUD agora tem uma engrenagem ao lado das vidas. O painel de pausa permite continuar, configurar ou sair da partida. O hiperespaço ganhou o efeito original `troca.wav`.
- O menu inicial ganhou História e Recordes. A história é opcional. O placar começa com os seis nomes e pontuações do lançamento 1.0 e salva os novos resultados no aparelho.

## 2026-12-11 — Prólogo e progressão da história

- A campanha começa com a fase 0, cerca de 21 segundos de asteroides destrutíveis. A simulação validou a travessia e a possibilidade de preservar as três vidas desviando das rochas oblíquas.
- A introdução fica disponível em História. Os capítulos sobre a artilharia, o primeiro contato e a rejeição da patrulha aparecem depois de concluir as fases 0, 1 e 2. O chefe transmite sua mensagem antes de começar os disparos.
- No emulador, conferi os capítulos ocultos antes da conclusão, o desbloqueio em sequência, a pausa durante a transmissão e a persistência após reabrir o jogo. Encerrei o emulador após a validação.

## 2026-12-11 — Campanha completa

- As fases 3 a 8 usam os mapas originais e modelos novos. A MiniNave muda após as fases 3 e 6, junto com o cenário e as respectivas entradas do Diário de viagem.
- Os chefes das fases 7 e 8 têm os primeiros padrões de bullet hell do projeto. A fase 8 encerra a campanha.
- As configurações permitem restaurar, com confirmação, o diário e os recordes. Conferi a progressão acelerada e a restauração no emulador e encerrei a instância após os testes. O próximo ajuste de dificuldade depende de partidas completas em ritmo normal.

## 2026-12-11 — Supertiro do chefe e laser especial

- A nave branca da fase 3 carrega um feixe vertical com aviso de trajetória e mira fixa. O efeito incorpora a folha histórica de cabeças de tiro.
- A MiniNave 3 tem um laser central perfurante nas fases 7 e 8. O botão circular mostra cinco usos por fase e recargas de 60, 30, 15, 15 e 15 segundos de voo.
- Verifiquei na simulação a trajetória, o dano, a perfuração, a recarga e o reinício a cada fase. No emulador, conferi o aviso do chefe, a ativação por toque e o congelamento da recarga quando o jogo é pausado.

## 2026-12-11 — Free Play

- Adicionei uma entrada no menu para começar qualquer fase com invencibilidade opcional e pontuação de treino. Concluir uma partida de Free Play mantém os recordes e o Diário de viagem da campanha.
- O acesso está aberto durante o desenvolvimento. A condição preparada para a versão futura requer vencer a fase 8 da campanha. Testei a prática e o retorno à campanha e encerrei o emulador.

## 2026-12-11 — Propulsão e disparos das MiniNaves

- Os dois bocais das três MiniNaves emitem jatos separados mesmo no nível gráfico zero. O tiro automático sai dos pontos marcados nas malhas, com uma salva de 1, 2 ou 4 tiros conforme a nave.
- Use o Free Play nas fases 0, 4 e 7 para conferir cada nave. Validei as origens, a inclinação e os extremos do ajuste gráfico no emulador. A próxima verificação é a leitura das salvas em uma partida normal no celular.

## 2026-12-11 — Segunda etapa do chefe final

- A barra de vida marca a transição da fase 8. A segunda etapa alterna ataques de três canhões, com escudo durante aviso e disparo e recuperação vulnerável.
- Validei o fluxo da fase 8 no emulador com avanço controlado. Para retomar, inicie a fase 8 no Free Play e jogue o combate em ritmo normal para testar a leitura dos avisos e os intervalos.

## 2026-12-11 — Identidade visual do menu

- A nave animada agora tem espaço próprio e resolve a sobreposição de faces por pixel. O título e os botões usam as fontes do lançamento, com botões metálicos recriados para toque.
- Validei em duas proporções de tela. A próxima confirmação é abrir o APK no S23+ e observar o giro completo da nave e a leitura dos rótulos.

## 2026-12-11 — Renderização das malhas em voo

- Menu e voo passaram a usar o mesmo cálculo de profundidade por pixel. Conferi a MiniNave nas fases 0, 4 e 7, os asteroides, os esquadrões e as sete malhas de chefes no emulador.
- Para retomar em aparelho físico, compare as fases 0, 4 e 7 com as capturas do S23+ e meça o tempo de quadro nas formações densas.
