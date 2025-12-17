# Trabalho de Programação Orientada a Objetos - Fltro de Agenda

**Disciplina:** Programação Orientada a Objetos  

**Aluno:** Pedro Paulo Marques Carneiro 

**Matrícula:** 2312529GCOM

---

## Descrição do Projeto

Este projeto implementa um sistema de gerenciamento de compromissos para a agenda de um professor. O software lê uma lista de compromissos brutos, calcula suas prioridades baseadas em regras de negócio específicas e resolve conflitos de horário.

O objetivo é maximizar a "importância" total dos compromissos agendados, decidindo quais devem ser confirmados, quais devem ser adiados e quais precisam ser cancelados.

---

## Descrição de Pacotes, Classes e Métodos

---

### 1. Pacote `domain` (Modelo)

* **`Compromisso` (Classe Abstrata):**
    * Representa a estrutura base de qualquer item da agenda.
    * Contém atributos como `id`, `data`, `hora`, `duracaoMinutos`, `grauPrioridade` e `idConflitante`.
    * **Método `FatorFinal()`:** Retorna o **Fator Multiplicador** (constante por tipo) do compromisso.
    * **Método `getDescricao()`:** Retorna a descrição do compromisso conforme o tipo (ex: "Reuniao de Departamento").
    * **Método `getExibicaoExtra()` (Abstrato):** Implementado pelas subclasses para exibir a informação final específica no relatório (ex: "Nível: Graduação", "Local: Sala 301").

* **Subclasses (`Aula`, `Orientacao`, `Reuniao`, `Evento`, `Particular`):**
    * Herança e implementação de atributos e lógicas específicas (ex: `disciplina` para Aula, `motivo` para Particular).
    * Cada uma implementa **`getFatorBase()`** para definir seu peso base.

### 2. Pacote `utils` (Utilitários)

* **`LerAgenda`:**
    * **`lerArquivo(String caminho)`:** Faz o *parsing* do `agenda.txt`. Lê cada linha, identifica o tipo e instancia o objeto `Compromisso` concreto correspondente (polimorfismo), retornando a lista completa.

* **`ComparadorPrioridade`:**
    * Implementa a interface `Comparator<Compromisso>`.
    * Define a ordem principal: $\text{Prioridade Total} = (\text{Grau} \times \text{Fator})$.
    * Define critérios de desempate sequenciais: $\text{Data/Hora} \rightarrow \text{Prioridade do Tipo} \rightarrow \text{Descrição}$.

* **`GeraRelatorios`:**
    * **`gerarRelatorioCompleto(...)`:** Gera `relatcompromissos.txt`, ordenado por ID (crescente), incluindo todos os dados e a linha extra (`getExibicaoExtra()`).
    * **`gerarRelatorioAdiados(...)`:** Gera `relatadiados.txt`, ordenando a lista de adiados por $\text{Prioridade Total}$ (decrescente).
    * **`gerarRelatorioCancelados(...)`:** Gera `relatcancelados.txt`, ordenando a lista de cancelados por $\text{Prioridade Total}$ (decrescente).

###3. Pacote `Enumerations`

* **`Ecompromissos`:**
	*Classe unica no pacote, serve como organizador e enumerador, faz o instanciamento das prioridades.
	
### 4. Pacote `main`

* **`Main`:**
    * Classe principal. Orquestra a leitura, ordenação (usando `ComparadorPrioridade`), aplicação do filtro de agenda, e a geração de todos os relatórios de saída.
    * Executa a leitura de `posicoes.txt` e calcula a soma das durações para gerar `resultado.txt`.
    
---

## Execução do projeto

---

O projeto foi desenvolvido e testado em ambiente Linux (Ubuntu, wsl).

* **(IMPORTANTE: Tive alguns problemas para conseguir executar pelo wsl o makefile no eclipse. por isso, os resultados devem sair diretamente no src do projeto.)**.

### Requisitos
- Java (JDK 17 ou superior)
- make

### Como executar
* **é de importancia manter os arquivos agenda.txt e posicoes.txt no src, pois o makefile esta direcionado para esta pasta.**

```bash
cd src
make
make run
    