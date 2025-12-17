# Trabalho de Programação Orientada a Objetos - Filtro de Agenda

## Autor

* **Nome:** Pedro Paulo Marques Carneiro
* **Matrícula:** 2312529GCOM

---

## Descrição das Estruturas (Classes)

Descrição da hierarquia de `struct s` usada para simular a Orientação a Objetos, conforme definido em `compromisso.h`.

* **`Compromisso` (Base):**
    * Struct base que contém todos os dados comuns (ID, data, hora, duração, etc.) e ponteiros de função para métodos "virtuais" (cálculo de prioridade, descrição, impressão).

* **`DadosAula` (Derivada):**
    * Armazena dados específicos de aulas (disciplina, tipoCurso).

* **`DadosOrientacao` (Derivada):**
    * Armazena dados específicos de orientação (orientado, tipoCurso, dataDefesa).

* **`DadosReuniao` (Derivada):**
    * Armazena dados específicos de reunião (assunto).

* **`DadosEvento` (Derivada):**
    * Armazena dados específicos de evento (evento, local).

* **`DadosParticular` (Derivada):**
    * Armazena dados específicos de compromisso particular (motivo, local).

* **`Lista` / `No`:**
    * Lista encadeada genérica (usando `void*`) para armazenar os compromissos, conforme `lista.h`.

* **`Relatorios`:**
    * Struct definida em `relatorios.h` que armazena os arrays de ponteiros (`void**`) para os compromissos confirmados, adiados, cancelados e completos, facilitando o retorno da função de processamento.

---

## Descrição dos Módulos e Métodos

* **`compromisso.c / .h`:**
    * `instanciaCompromisso(FILE*)`: Função que lê o ID/Tipo do `agenda.txt`, pula linhas em branco e chama a função de instância correta.
    * `instancia...(FILE*, int)`: Funções construtoras privadas que leem os detalhes de um tipo de compromisso, alocam a `struct` derivada e conectam os ponteiros de função.
    * `preInstancia(Compromisso*)`: Função setter chamada após a instanciação para calcular e armazenar em cache os valores de timestamp (início e fim), prioridade final (Grau * Fator) e descrição.
    * `freeCompromisso(void*)`: Função destrutora genérica, usada pela lista para liberar a memória de qualquer tipo de compromisso.
    * `getPrioridade... (void*)`: Implementações privadas para o cálculo de prioridade.
    * `getDescricao... (void*)`: Implementações privadas para a geração da descrição.
    * `...Print(void*, FILE*)`: Implementações privadas dos métodos polimórficos de impressão para o relatório completo.

* **`lista.c / .h`:**
    * `iniciaLista()`: Aloca e inicializa uma nova `Lista`.
    * `insertLista(Lista*, void*)`: Adiciona um novo nó (com dado `void*`) ao final da lista.
    * `freeLista(Lista*, void (*)(void*))`: Libera toda a memória da lista, chamando a função de `freeData` para cada nó.
    * `arrayList(const Lista*)`: Converte a lista encadeada em um array (`void**`) para uso com `qsort`.

* **`utils.c / .h`:**
    * `rLinha(FILE*, char*, int)`: Função para leitura de linha, que remove os caracteres `\n` e `\r`.
    * `dataToTimestamp(char*, char*)`: Converte strings de data/hora em um `long long` (timestamp).
    * `getFTimestamp(long long, int)`: Calcula o timestamp final com base no início e na duração.
    * `timestampToData(...)` / `timestampToHora(...)`: Funções inversas para formatar a saída dos relatórios.

    
* **`relatorios.c / .h`:**
    * `conflictQsortmanagement(const Lista*)`: Função principal. Primeiro, ordena todos os compromissos pela prioridade total. Em seguida, itera sobre eles tentando inseri-los na lista de confirmados, verificando conflitos apenas contra quem já entrou na lista.
    * `comparaPrioridadePrincipal(const void*, const void*)`: Comparador "mestre" usado na ordenação inicial. Segue a hierarquia: Prioridade Total (Desc) -> Data/Hora (Asc) -> Peso do Tipo (Desc) -> Descrição (Asc).
    * `getPesoTipo(TipoCompromisso)`: Retorna o peso numérico do tipo para desempate (Reunião=5 ... Orientação=1).
    * `compara...(const void*, const void*)`: Funções de comparação específicas para ordenar os arrays finais de acordo com o solicitado em cada relatório (Data, Prioridade, Duração ou ID).
    * `relatorio...(void**, int)`: Funções específicas para escrever cada um dos 4 arquivos de relatório.
    * `resultado(const Relatorios*, int, int, int, int)`: Função que gera o `resultado.txt` somando as durações nos índices especificados pelo `posicoes.txt`.