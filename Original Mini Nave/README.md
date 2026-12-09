# Original Mini Nave

Referência do Mini Nave K-Bum 1.0, lançado em 29/08/2010 segundo o site arquivado. O instalador credita Guilherme Pinho Mattioli, Pamela de Assis Beltrani e Bruno Kostiuk.

| Pasta | Conteúdo |
| --- | --- |
| [codigo](codigo) | Fontes históricas em C++, com a solução Win32 e o ponto de entrada da cópia de Bruno. |
| [dados](dados) | 28 mapas FMP e 35 imagens PNG cujo caminho aparece no executável original. Os arquivos foram copiados do próprio instalador. |
| [documentacao](documentacao) | [Manual original](documentacao/Manual%20original.pdf) e [inventário da versão 1.0](documentacao/Instalador%201.0.tsv), com tamanho e SHA-256. |
| [ferramentas](ferramentas) | Extração do instalador e recompilação Win32. |
| `execucao` | Cópia local extraída, com o executável, DLLs, áudio e arquivos iniciais de configuração e recordes. A pasta é ignorada pelo Git. |
| `build` | Pacote local recompilado. A pasta é ignorada pelo Git. |

## Recuperar e abrir o lançamento 1.0

Na raiz do repositório, com o instalador arquivado disponível, execute o comando abaixo. Ele confere o SHA-256 do instalador e extrai os 102 arquivos para `Original Mini Nave/execucao`. Use `--instalador` para indicar outra cópia idêntica ou `--destino` para extrair em um diretório novo.

```sh
python3 "Original Mini Nave/ferramentas/extrair_original.py"
```

No Windows, abra `Mini Nave K-Bum.exe` com a pasta `execucao` como diretório de trabalho. Os caminhos dos mapas, imagens e sons são relativos a essa pasta, e o jogo grava os recordes nela. A extração exige um destino novo para preservar eventuais recordes e configurações já gravados. Para conferir o conteúdo sem extrair, use `--listar`.

O executável recuperado é Windows x86, depende da SDL 1.2, SDL_image, SDL_mixer, OpenGL e do runtime VC90. A validação confirmou os 69 caminhos de mapas, imagens e sons referenciados no binário.

## Recompilar para Windows x86

O [script de build](ferramentas/compilar_original.py) usa o Visual C++ via Proton Experimental para compilar as fontes e o `lld-link` para ligar o executável. Os cabeçalhos e as bibliotecas x86 da SDL vêm de `SDL_VC_PUC(2).zip`. Use os caminhos das ferramentas instaladas. Por exemplo, nesta máquina, a partir da raiz do repositório:

```sh
python3 "Original Mini Nave/ferramentas/compilar_original.py" \
  --proton "/mnt/D_M2_2T/SteamLibrary/steamapps/common/Proton - Experimental" \
  --msvc "/mnt/C_Windows/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.40.33807" \
  --windows-sdk "/mnt/C_Windows/Program Files (x86)/Windows Kits/10" \
  --sdk-version 10.0.22621.0
```

O pacote recompilado sai em `build`. Abra `Mini Nave K-Bum.exe` com essa pasta como diretório de trabalho. O script monta os mesmos caminhos relativos do lançamento e acrescenta `graficos/vidro.png` usando a imagem de 200 × 60 `botaomenuvid.png` do instalador, pois a cópia de Bruno carrega o nome antigo. Use `--destino` para gerar outra cópia sem sobrescrever uma saída existente.

Para rodar pelo Steam no Linux, adicione o executável como jogo não Steam, defina o diretório inicial como a pasta do pacote e selecione Proton Experimental em Compatibilidade.

No Proton Experimental 11.0, o build abriu o menu e a tela de controles, iniciou a fase 1, respondeu ao movimento e ao disparo e abriu a pausa. O jogo também abriu um fluxo de áudio no PipeWire e gravou os três arquivos de recordes ao sair pelo menu. A comparação da campanha completa com o lançamento continua pendente.

## Estudar o código

O [mapa técnico](MAP.md) aponta os fluxos de inicialização, menus, fases e recordes. A [triagem do acervo](documentacao/Acervo.md) explica a origem de cada conjunto e documenta as diferenças para o lançamento.

A solução histórica declara Visual C++ Win32 com o toolset v142. O SDK arquivado traz SDL 1.2.11, SDL_image 1.2.5 e SDL_mixer 1.2.7. A recompilação usa a cópia de Bruno e os módulos recuperados, preservando os arquivos históricos. Use `execucao` para comparar com o executável distribuído em 2010.
