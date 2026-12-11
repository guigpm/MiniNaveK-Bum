# Frota da campanha

As novas malhas usam as silhuetas e cores do Mini Nave K-Bum 1.0 como referência. O jogo lê os mesmos arquivos OBJ e MTL disponíveis para edição.

| Modelo | Referência no jogo de 2010 | Adaptação |
| --- | --- | --- |
| [MiniNave 1](app/src/main/assets/modelos/mininave-1.obj) | Nave laranja e metálica do prólogo até a fase 3 | Casco com placas âmbar, asas de titânio, dois exaustores e uma saída central para o feixe de mineração. Inclina nas manobras laterais. |
| [Flux](app/src/main/assets/modelos/flux.obj) | Disco lima com cúpula azul | Casco circular com cúpula em relevo. Corrige a trajetória na direção do jogador. |
| [Marco](app/src/main/assets/modelos/marco.obj) | Nave verde com laterais claras | Asas angulares e cockpit verde-azulado. Oscila lateralmente em formação. |
| [Chefe da fase 2](app/src/main/assets/modelos/chefe-2.obj) | Primeiro quadro de `boss.png` e lógica de `fase2()` | Asas longas, núcleo elevado e dois canhões. Entra pelo topo, faz uma varredura lateral e alterna seis tiros por rajada. |
| [Meteoro](app/src/main/assets/modelos/meteoro.obj) | Obstáculo móvel que acompanha as ondas | Volume irregular facetado. Os mapas originais continuam definindo onde os meteoros entram. |

| Modelos adicionais | Uso na campanha |
| --- | --- |
| [MiniNave 2](app/src/main/assets/modelos/mininave-2.obj) e [MiniNave 3](app/src/main/assets/modelos/mininave-3.obj) | A primeira combina placas metálicas humanas com componentes recuperados e tem um canhão à frente de cada propulsor. A última retoma a asa delta do ícone e tem duas saídas de tiro em cada lançador. |
| [Crywolves](app/src/main/assets/modelos/crywolves.obj), [Tifiz](app/src/main/assets/modelos/tifiz.obj) e [Drake](app/src/main/assets/modelos/drake.obj) | Esquadrões das fases 3 a 5, com silhuetas baseadas nos quadros do sprite original. |
| [BizoroX](app/src/main/assets/modelos/bizorox.obj), [Purple Reavens](app/src/main/assets/modelos/purple-reavens.obj), [Chaos Knight](app/src/main/assets/modelos/chaos-knight.obj) e [Axe](app/src/main/assets/modelos/axe.obj) | Restante da frota das fases 5 a 8, com movimento definido em `Flight`. |
| [Chefe 3](app/src/main/assets/modelos/chefe-3.obj), [Chefe 4](app/src/main/assets/modelos/chefe-4.obj), [Chefe 5](app/src/main/assets/modelos/chefe-5.obj) e [Chefe 6](app/src/main/assets/modelos/chefe-6.obj) | Interceptadores que perseguem a nave. O chefe 6 é uma variante do modelo que o original reutilizava. |
| [Chefe 7](app/src/main/assets/modelos/chefe-7.obj) e [Chefe 8](app/src/main/assets/modelos/chefe-8.obj) | Naves de grande porte com padrões de bullet hell. |

## Abrir e editar

As três malhas têm dois pontos `p` no grupo `propulsao`. O grupo `disparo` marca a ponta central da MiniNave 1, as pontas laterais da MiniNave 2 e as quatro saídas dos lançadores da MiniNave 3. As coordenadas são definidas no [gerador de recursos](ferramentas/gerar_recursos.py).

No Blender, use **File → Import → Wavefront (.obj)** e mantenha [frota.mtl](app/src/main/assets/modelos/frota.mtl) ao lado dos arquivos. Use Z como eixo vertical. A MiniNave 1 aponta para −Y. Com a opção de separar por grupos, casco, asas, canhões e outras peças podem ser inspecionados separadamente. [Manual do Blender](https://docs.blender.org/manual/en/5.0/files/import_export/obj.html)

O [gerador](ferramentas/gerar_recursos.py) contém as formas e os materiais de referência. Para manter uma alteração reproduzível, edite o gerador e rode `python3 android/ferramentas/gerar_recursos.py` na raiz. Se editar um OBJ à mão, preserve a versão editada antes de regenerar, pois o gerador recria os arquivos.

A MiniNave 3 do ícone antigo inspirou a silhueta do novo ícone.
