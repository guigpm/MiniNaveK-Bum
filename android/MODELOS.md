# Frota das fases 1 e 2

As novas malhas usam as silhuetas e cores do Mini Nave K-Bum 1.0 como referência. O jogo lê os mesmos arquivos OBJ e MTL disponíveis para edição.

| Modelo | Referência no jogo de 2010 | Adaptação |
| --- | --- | --- |
| [MiniNave 1](app/src/main/assets/modelos/mininave-1.obj) | Nave laranja e metálica do jogador nas duas fases | Casco com placas âmbar, asas de titânio e dois exaustores. Inclina nas manobras laterais. |
| [Flux](app/src/main/assets/modelos/flux.obj) | Disco lima com cúpula azul | Casco circular com cúpula em relevo. Corrige a trajetória na direção do jogador. |
| [Marco](app/src/main/assets/modelos/marco.obj) | Nave verde com laterais claras | Asas angulares e cockpit verde-azulado. Oscila lateralmente em formação. |
| [Chefe da fase 2](app/src/main/assets/modelos/chefe-2.obj) | Primeiro quadro de `boss.png` e lógica de `fase2()` | Asas longas, núcleo elevado e dois canhões. Entra pelo topo, faz uma varredura lateral e alterna seis tiros por rajada. |
| [Meteoro](app/src/main/assets/modelos/meteoro.obj) | Obstáculo móvel que acompanha as ondas | Volume irregular facetado. Os mapas originais continuam definindo onde os meteoros entram. |

## Abrir e editar

No Blender, use **File → Import → Wavefront (.obj)** e mantenha [frota.mtl](app/src/main/assets/modelos/frota.mtl) ao lado dos arquivos. Use Z como eixo vertical. A MiniNave 1 aponta para −Y. Com a opção de separar por grupos, casco, asas, canhões e outras peças podem ser inspecionados separadamente. [Manual do Blender](https://docs.blender.org/manual/en/5.0/files/import_export/obj.html)

O [gerador](ferramentas/gerar_recursos.py) contém as formas e os materiais de referência. Para manter uma alteração reproduzível, edite o gerador e rode `python3 android/ferramentas/gerar_recursos.py` na raiz. Se editar um OBJ à mão, preserve a versão editada antes de regenerar, pois o gerador recria os arquivos.

A MiniNave 3 do ícone antigo inspirou a silhueta do novo ícone. As malhas da MiniNave 2, da MiniNave 3 e das naves e chefes das fases seguintes serão feitas quando esses trechos entrarem no remake.
