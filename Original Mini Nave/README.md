# Original Mini Nave

Referência do Mini Nave K-Bum 1.0, lançado em 29/08/2010 segundo o site arquivado. O instalador credita Guilherme Pinho Mattioli, Pamela de Assis Beltrani e Bruno Kostiuk.

| Pasta | Conteúdo |
| --- | --- |
| [codigo](codigo) | Fontes históricas em C++, com a solução Win32 e o ponto de entrada da cópia de Bruno. |
| [dados](dados) | 28 mapas FMP e 35 imagens PNG cujo caminho aparece no executável original. Os arquivos foram copiados do próprio instalador. |
| [documentacao](documentacao) | [Manual original](documentacao/Manual%20original.pdf) e [inventário da versão 1.0](documentacao/Instalador%201.0.tsv), com tamanho e SHA-256. |
| [ferramentas](ferramentas) | Extração reproduzível do instalador, usando Python 3 e a biblioteca padrão. |
| `execucao` | Cópia local extraída, com o executável, DLLs, áudio e arquivos iniciais de configuração e recordes. A pasta é ignorada pelo Git. |

## Recuperar e abrir o lançamento 1.0

Na raiz do repositório, com o instalador arquivado disponível, execute o comando abaixo. Ele confere o SHA-256 do instalador e extrai os 102 arquivos para `Original Mini Nave/execucao`. Use `--instalador` para indicar outra cópia idêntica ou `--destino` para extrair em um diretório novo.

```sh
python3 "Original Mini Nave/ferramentas/extrair_original.py"
```

No Windows, abra `Mini Nave K-Bum.exe` com a pasta `execucao` como diretório de trabalho. Os caminhos dos mapas, imagens e sons são relativos a essa pasta, e o jogo grava os recordes nela. A extração exige um destino novo para preservar eventuais recordes e configurações já gravados. Para conferir o conteúdo sem extrair, use `--listar`.

O executável recuperado é Windows x86, depende da SDL 1.2, SDL_image, SDL_mixer, OpenGL e do runtime VC90. A validação confirmou os 69 caminhos de mapas, imagens e sons referenciados no binário. Neste ambiente, o teste de execução foi interrompido antes da abertura do jogo porque Wine e Xvfb não conseguiram inicializar seus sockets.

## Estudar o código

O [mapa técnico](MAP.md) aponta os fluxos de inicialização, menus, fases e recordes. A [triagem do acervo](documentacao/Acervo.md) explica a origem de cada conjunto e documenta as diferenças para o lançamento.

A solução histórica declara Visual C++ Win32 com o toolset v142. O arquivo `SDL_VC_PUC(2).zip` do acervo traz os cabeçalhos e bibliotecas x86 da SDL 1.2.11, SDL_image 1.2.5 e SDL_mixer 1.2.7. Para investigar a compilação, configure os diretórios `include` e `lib` do SDK nas propriedades de Win32 do Visual Studio. A cópia de código ainda precisa de uma verificação de compilação e de uma resolução para o carregamento de `vidro.png`. Use o executável extraído para observar o lançamento.
