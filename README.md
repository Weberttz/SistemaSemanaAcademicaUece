# Sistema de Gerenciamento de Inscrições em Eventos Acadêmicos

Trabalho prático da disciplina de Estrutura de Dados — 2026.2, da Universidade Estadual do Ceará (UECE), ministrada pelo professor Bonfim Amaro Junior.

O sistema gerencia as inscrições de estudantes em atividades de uma semana acadêmica, como palestras, oficinas e minicursos. Cada atividade possui capacidade limitada, lista de inscritos e fila de espera. Quando uma vaga é disponibilizada, os estudantes da fila são promovidos automaticamente, respeitando a ordem de chegada.

## Requisitos

- Ambiente Linux;
- GCC com suporte ao padrão C11;
- GNU Make;
- Bash e `diff` (para executar os testes automatizados).

A implementação utiliza a biblioteca padrão de C, sem dependências externas para as estruturas de dados. Em distribuições Debian ou Ubuntu, caso as ferramentas de compilação não estejam instaladas:

```bash
sudo apt install build-essential
```

## Compilação e execução

Na raiz do projeto, execute:

```bash
make clean
make
```

O Makefile cria os diretórios `objects/` e `bin/`, compila os arquivos-fonte e gera o executável `bin/eventos`. O comando `make clean` remove os produtos da compilação sem apagar os fontes ou os testes.

Para executar o programa diretamente no terminal:

```bash
./bin/eventos
```

O sistema recebe comandos pela entrada padrão (`stdin`) e escreve as respostas na saída padrão (`stdout`), sem menus ou mensagens de interação. Também é possível utilizar arquivos de entrada:

```bash
./bin/eventos < tests/t01.in
```

Para salvar a saída e compará-la com o resultado esperado:

```bash
./bin/eventos < tests/t01.in > resultado.out
diff -Z tests/t01.out resultado.out
```

A ausência de diferenças indica que as saídas coincidem, desconsiderando espaços ao final das linhas.

## Comandos disponíveis

Os comandos devem ser informados em letras maiúsculas, um por linha. Os códigos das atividades, matrículas, capacidades e incrementos devem ser inteiros positivos. Títulos e nomes devem ser escritos sem espaços, podendo utilizar `_` como separador.

| Comando | Descrição |
| --- | --- |
| `CRIAR a c titulo` | Cadastra a atividade de código `a`, capacidade inicial `c` e título informado. |
| `INSCREVER a m nome` | Inscreve o estudante de matrícula `m` na atividade `a` ou o acrescenta à fila de espera. |
| `CANCELAR a m` | Cancela uma inscrição ou reserva. Se uma vaga for liberada, promove o primeiro estudante da fila, quando houver. |
| `AUMENTAR a d` | Aumenta a capacidade da atividade em `d` vagas e promove os estudantes em espera, conforme a disponibilidade. |
| `BUSCAR a` | Exibe os dados da atividade. |
| `INSCRITOS a` | Exibe a quantidade e as matrículas dos estudantes inscritos, na ordem da lista. |
| `ESPERA a` | Exibe a quantidade e as matrículas dos estudantes na fila, na ordem FIFO. |
| `LISTAR` | Lista as atividades em ordem crescente de código. |
| `ARVORE` | Exibe a quantidade de atividades e a altura da árvore. |
| `HISTORICO` | Exibe os eventos registrados em ordem cronológica. |
| `RELATORIO` | Exibe um resumo das atividades, suas capacidades e quantidades de inscritos e de estudantes em espera. |
| `FIM` | Encerra a execução e libera a memória das estruturas. |

A mesma matrícula pode participar de atividades distintas, mas não pode estar inscrita ou aguardando mais de uma vez na mesma atividade. O histórico registra as operações bem-sucedidas, e não as consultas.

### Exemplo de execução

Entrada:

```text
CRIAR 10 1 Oficina_Python
INSCREVER 10 101 Ana
INSCREVER 10 102 Bruno
CANCELAR 10 101
INSCRITOS 10
ESPERA 10
FIM
```

Saída esperada:

```text
OK CRIAR 10
OK INSCRITO 10 101
OK ESPERA 10 102 1
OK CANCELADO_INSCRITO 10 101
PROMOVIDO 10 102
INSCRITOS 10 1 102
ESPERA 10 0
FIM
```

## Organização do projeto

```text
.
├── include/          # Interfaces dos TADs e definições compartilhadas (.h)
├── src/              # Implementação dos módulos (.c)
├── tests/            # Entradas (.in) e saídas esperadas (.out)
├── objects/          # Arquivos intermediários, gerados pelo Makefile
├── bin/              # Executável eventos, gerado pelo Makefile
├── Makefile
├── automacao.sh      # Execução e comparação dos testes
├── gerar_test.sh     # Geração de entradas para o teste de volume
├── manifesto.json   # Identificação da equipe e participação dos integrantes
├── relatorio.pdf    # Relatório técnico do trabalho
└── README.md
```

### Estruturas de dados

| Módulo | Responsabilidade |
| --- | --- |
| `estudante` | Representação do estudante, com matrícula e nome. |
| `lista` | Lista simplesmente encadeada de inscritos, com ponteiros para o início e o fim. |
| `fila` | Fila encadeada de espera, com política FIFO e cancelamento por matrícula. |
| `atividade` | Integração da lista e da fila, controle da capacidade e dos contadores, inscrições, cancelamentos e promoções. |
| `abb` e `avl` | Implementação de uma única árvore binária de busca autobalanceada (AVL), indexada pelo código da atividade. O módulo ABB concentra as operações de consulta e percurso; o módulo AVL realiza as modificações e o balanceamento. |
| `historico` | Lista encadeada global de eventos, armazenados por valor e em ordem cronológica. |
| `main` | Interpretação dos comandos, validações, integração dos módulos e liberação das estruturas ao encerrar o programa. |

A arquitetura, os fluxos de operação, as invariantes e a análise das complexidades são detalhados no [relatório técnico](relatorio.pdf).

## Testes

Os arquivos `.in` contêm os comandos enviados ao programa e os arquivos `.out` contêm as respostas esperadas. Cada teste inicia uma nova execução, com as estruturas inicialmente vazias.

| Arquivo | Finalidade |
| --- | --- |
| `t01` | Cadastro, busca, rejeição de códigos duplicados, ordenação, contagem e altura da árvore. |
| `t02` | Inscrições até o limite da capacidade e entrada na fila FIFO. |
| `t03` | Cancelamentos, remoção em diferentes posições da fila e promoção de estudantes. |
| `t04` | Aumento de capacidade e múltiplas promoções em ordem FIFO. |
| `t05` | Integração entre atividades, histórico, relatório e preservação do estado após operações inválidas. |
| `t06` | Teste de volume com grande quantidade de atividades e solicitações de inscrição. |
| `t_pdf` | Exemplo de execução apresentado no enunciado do trabalho. |
| `t_invariante01` a `t_invariante07` | Cenários específicos para as sete invariantes exigidas pelo enunciado. |

Para compilar e executar todos os pares de testes disponíveis, utilize:

```bash
bash automacao.sh
```

O script compara as saídas produzidas com os respectivos arquivos `.out` e informa `PASSOU`, `FALHOU` ou `SEM SAÍDA ESPERADA` para cada entrada.

O script `gerar_test.sh` é opcional e sobrescreve `tests/t06.in`; não é necessário executá-lo para utilizar os testes fornecidos. Caso seja utilizado, a saída esperada desse teste deverá ser revista independentemente.

## Limitações conhecidas

- Os dados são mantidos em memória durante a execução. Não há persistência entre execuções, interface gráfica ou banco de dados, funcionalidades que não são exigidas pelo trabalho.
- Títulos e nomes são limitados a 99 caracteres e não admitem espaços.
- A leitura atual utiliza `scanf()`. Comandos com argumentos ausentes, excedentes ou malformados podem não ser rejeitados integralmente antes de uma alteração de estado.
- Valores que ultrapassem a faixa do tipo `int`, assim como falhas de alocação de memória em determinadas operações, não são tratados integralmente.
- A remoção de atividades da árvore não é disponibilizada como comando do sistema, pois é uma funcionalidade opcional no enunciado.

## Documentação

- [Relatório técnico](relatorio.pdf): arquitetura, diagramas, complexidades, invariantes, testes, limitações e participação dos integrantes.
- [Manifesto](manifesto.json): identificação da equipe, integrantes, percentuais de participação e comandos de compilação e execução.

Universidade Estadual do Ceará — UECE | Estrutura de Dados — 2026.2
