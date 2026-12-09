# Triagem do acervo

## Lançamento 1.0

- O instalador da raiz e os dois instaladores homônimos em `Mini Nave Site (hd1)/download` e `Mini Nave Site (hd1) -- Teste/download` têm o mesmo SHA-256, `f80ea013b75ed4d71627ca0a1d1de7be13c4aa71283496440a1698a9c7309957`.
- A extração estática do pacote Clickteam recuperou os 102 arquivos do [inventário](Instalador%201.0.tsv). O executável interno, `Mini Nave K-Bum.exe`, tem 135.168 bytes e SHA-256 `72682761bda25d8df171db99f161a736e653f1361f10112c0110bbaccec80233`. O cabeçalho PE registra 29/08/2010, data que coincide com a página de downloads arquivada.
- Os 28 mapas e os sete arquivos de áudio do instalador têm cópias idênticas em `_ATUALIZADO_`. Entre os arquivos gráficos de mesmo nome, 44 são idênticos e há variantes de `cinturao.PNG` e `tiroChefeFase2.PNG`. O instalador ainda tem `cinturaobase.PNG` e um cache `Thumbs.db` sem equivalente em `_ATUALIZADO_`. A cópia de estudo usa os bytes empacotados.
- O instalador também contém arquivos de edição e sobras, como `menu2.xcf`, a subpasta `Tiro da Nave` e `mjogo - BK.ogg`. Eles podem ser consultados na extração local e constam no inventário. A seleção de dados versionáveis segue os caminhos do binário e mantém o áudio e as DLLs na extração local.

## Código selecionado

- Os módulos e projetos do Visual Studio vieram de `Mini Nave K-Bum _ATUALIZADO_`. O caminho de depuração do executável extraído aponta para uma build antiga dessa pasta, mas o executável de `_ATUALIZADO_/Release` tem outro hash. O `main_K-Bum.cpp` encontrado nessa pasta só contém partes do carregamento e do menu.
- O ponto de entrada de `Mini Nave K-Bum _BRUNO_` contém `main`, as oito fases e 67 dos 69 caminhos de recursos identificados no binário. Entre as diferenças, ele carrega `graficos/vidro.png`, ausente no acervo, enquanto o executável usa `botaomenuvid.png` e `botokvid.png`. Os dois arquivos `Inimigos_Comportamento` de Bruno são idênticos aos de `_ATUALIZADO_`. Os arquivos `objetivos.cpp` e `objetivos.h` ficaram no acervo porque a solução e o ponto de entrada selecionados não os usam.
- Os três conjuntos antigos de novembro e a cópia de 03/12/2009 registram versões anteriores e compartilham menos caminhos com o executável 1.0. As fontes selecionadas conservam os bytes e os cabeçalhos originais, incluindo a licença indicada pelo SDLMappy.

## Material mantido no acervo bruto

| Material | Evidência e classificação |
| --- | --- |
| `Baloes` e `Fisica-Projeto` | Projetos de estudo com pontos de entrada próprios, mesmo quando usam Chien2D. |
| `versaum ALFA` | Protótipo com aeronaves, mídia de nuvens e um `main_imagem.cpp` próprio. O vínculo direto com a 1.0 ficou sem confirmação. |
| `OLD/Mini_Nave_K-BUM_Beta1`, snapshots de 2009 e `OLD/instalador-completo` | Versões e empacotamentos históricos. O executável de `instalador-completo` tem hash diferente do 1.0. |
| `OLD/Mapas`, `OLD/Mapas 2.0`, `Novos Graficos`, `Pam Estudos Pixel Art`, artes soltas e vídeos em `Gui` | Material de produção ou estudo. As cópias escolhidas foram aquelas identificadas no executável e recuperadas do instalador. |
| Sites históricos | Fontes para história, instruções e cronologia. A página de downloads registra Demo 0.8.9 em 01/09/2009, Demo 1.0.2 em 06/12/2009, RC1 em 11/12/2009, RC2 em 10/03/2010, 1.0 em 29/08/2010 e RC3 em 29/07/2011 como candidato à 2.0. |
| `instalador`, `instalador_criador.exe` e `SDL_VC_PUC(2).zip` | Kit de distribuição e SDK histórico. A versão recuperada usa as dependências do próprio pacote Clickteam. |
| `.dropbox*`, arquivos do IDE, objetos, caches e cópias conflitantes | Metadados e saídas do ambiente de trabalho antigo. |
