# Instruções do projeto

## Antes de começar

1. Leia o [CONTEXT.md](CONTEXT.md) da raiz. Ele reúne o **contexto atual do projeto**. Ao enviar uma tarefa a um agente de IA, inclua a versão vigente desse arquivo junto com as instruções da tarefa.
2. Leia o [MEMORY.md](MEMORY.md) da raiz. Este é o **arquivo de memória de trabalho do projeto**. Ele registra decisões tomadas, estado confirmado, verificações já executadas e pendências. Use-o para saber de onde retomar o trabalho.
3. Leia o [MAP.md](MAP.md) da raiz. Este é o **mapa geral do sistema**. Ele explica a organização do projeto e indica onde começar a rastrear uma rota, comando, job ou serviço, conforme esses pontos de entrada forem implementados.
4. Siga os links do mapa geral até o `MAP.md` mais próximo do código afetado, quando existir. Esses mapas locais detalham os fluxos, contratos e dependências do módulo. Confira no código ou na configuração atual os pontos dos quais a mudança depende.
5. Consulte o [TODO.md](TODO.md) para identificar pendências relacionadas à tarefa.

## Antes de concluir

- Sempre encerre o emulador Android usado nas validações depois do último teste. Confirme que a instância foi encerrada antes de concluir a tarefa.
- Mantenha o [README.md](README.md) da raiz atualizado com os objetivos do projeto, o estado atual e as decisões que mudem a direção do remake.
- Atualize o [CONTEXT.md](CONTEXT.md) quando mudarem os objetivos, a direção, as decisões em vigor ou o estado do projeto. Mantenha o resumo alinhado ao README, à memória e às pendências.
- Atualize o `MEMORY.md` da raiz com as decisões relevantes, os pontos de entrada afetados, as verificações feitas e o que ficou pendente. Mantenha o resumo atual e preserve o histórico das decisões.
- Atualize o `MAP.md` mais próximo do código quando mudar um fluxo, contrato, dependência ou ponto de entrada. Descreva como a operação funciona e onde ela se resolve. Se o módulo precisar de um guia próprio, crie um `MAP.md` no diretório dele e adicione um link no mapa do aplicativo ou no mapa geral.
- Registre as decisões técnicas no `DECISOES.md` mais próximo do módulo. Inclua o motivo da escolha, as alternativas relevantes e o que justificaria revê-la. Ligue o registro no mapa do módulo.
- Se uma mudança afetar tanto o estado do trabalho quanto o funcionamento do sistema, atualize os dois arquivos. Por exemplo, registre a migração e sua validação na memória e documente o novo caminho de execução no mapa do módulo.
- Registre no [TODO.md](TODO.md) os trabalhos adiados e os casos que exigem mudanças maiores. Descreva o que falta e aponte os arquivos ou fluxos envolvidos. Atualize a lista conforme o trabalho avançar e marque cada item como concluído após a validação.

## Commits

- Escreva mensagens de commit em primeira pessoa do singular e no passado. Descreva diretamente o que foi feito, como em `Atualizei o README do projeto`.
