# Azimute

Sistema de Gestão da Participação em Atividades da Unidade Escoteira Local (UEL).

## Sobre o projeto

O Azimute é um projeto de aplicativo móvel voltado à organização das atividades e ao acompanhamento da participação dos integrantes de uma Unidade Escoteira Local, também denominada Grupo Escoteiro.


## Objetivo

Aumentar o engajamento dos integrantes nas reuniões, atividades e eventos da UEL e reduzir o tempo gasto pelas lideranças com o registro e a consulta de frequência.


## Serviços previstos

| Serviço | Funcionalidades |
| --- | --- |
| Autenticação | Entrada no sistema, recuperação de senha e encerramento da sessão. |
| Controle de Acesso | Restrição de serviços e funções conforme o papel do usuário autenticado. |
| Perfil de Usuário | Consulta do próprio perfil, edição do nome de tratamento e definição de patrulha/equipe/matilha pelo Chefe Escotista. |
| Eventos e Atividades | Cadastro, consulta, atualização e remoção de reuniões, atividades e eventos. |
| Presença e Assiduidade | Registro e correção de presença, ausência e atraso, consulta ao histórico e tratamento de justificativas. |
| Materiais da Atividade | Administração da lista e das quantidades de materiais, solicitação de itens e resposta com disponibilidade e quantidade. |
| Usuários | Cadastro e manutenção dos dados dos integrantes da UEL. |
| Manutenção | Backup e restauração dos dados pelo Administrador. |


## API da lógica de negócio (Sprint 2)

Esta sprint implementa em C++ a API descrita no documento "Azimute – Projeto da API (Sprint 2)". O login e o cadastro de conta ficam para o final do projeto; por isso a API não tem serviço de autenticação e identifica quem pede pela sessão (`idSessao`).

| Serviço | Operações | Quem usa |
| --- | --- | --- |
| `ServicoUsuarios` | `registrar` | Dirigente da UEL |
| `ServicoAtividades` | `registrar`, `query` | Chefe Escotista |
| `ServicoPresenca` | `listMembers`, `record`, `recordingTime` | Chefe Escotista |
| `ServicoPresenca` | `query(FiltroHistorico)`, `attendancePercentage` | Jovem (só o próprio), Chefe (a própria seção), Dirigente (qualquer Jovem) |
| `ServicoPresenca` | `generatePendingAlerts`, `query(FiltroAlerta)` | Sistema (rotina interna) e Chefe |

Como usar, em resumo:
- A aplicação cria uma `Sessao` para o `Usuario` e chama `servico.add(sessao)`, que devolve o `idSessao`.
- Cada operação recebe o `idSessao`. O próprio serviço descobre o papel e a seção de quem pede e aplica as regras de acesso.
- Há um só contrato de consulta: `query(filtro, resultado, idSessao)` e `listMembers(idAtividade, resultado, idSessao)` recebem uma coleção do chamador. Retornam `false` se o acesso for recusado, sem mexer na saída. Em uma consulta aceita, os itens encontrados são acrescentados.
- As assinaturas públicas recebem interfaces, por exemplo `IColecao<IUsuario>&`. A implementação `Colecao<IUsuario, Usuario>` guarda cópias por valor. O resultado não depende da vida dos objetos no repositório. O cadastro continua a preencher o objeto de saída; não é preciso chamar `assign`.
- Na Sprint 6, menu e testes ainda constroem objetos concretos. Os testes funcionais chamam os serviços pelas interfaces. A criação por fábrica fica para a Sprint 7. Os três serviços recebem um `IRepositorio&` no construtor; o repositório deve viver mais que os serviços. O método existente `addParticipation` recebe um lote para que o repositório possa garantir a gravação integral.
- Regras do cliente (`Regra<T>`) podem ser plugadas com `servico.add(regra)`, sem mexer no framework.
- Os dados ficam em memória, no `Repositorio` (singleton). Os ids novos começam em 100.


## Estrutura do projeto

| Pasta ou arquivo | Conteúdo |
| --- | --- |
| `include/` | **Contratos públicos**: framework (`IColecao<T>`, `IIterador<T>`, `Regra<T>`, `IConsulta<T, F>` e seu alias `Consulta<T, F>`), serviços (`IServico`, `IServicoUsuarios`, `IServicoAtividades`, `IServicoPresenca`), dados e entidades (`IData`, `ISessao`, `IUsuario`, `IAtividade`, `IParticipacao`, `IAlerta`, `IJustificativa`, `IDados*`, `IFiltro*`) e `IRepositorio`. |
| `src/main.cpp` | Ponto de entrada: chama `menu()`. |
| `src/moduloConcre/` | **Só classes concretas**, cada uma implementando a sua interface: `Colecao<T>`/`Iterador<T>`, serviços (`ServicoUsuarios`, `ServicoAtividades`, `ServicoPresenca`), `Servico` (base concreta das sessões), `Sessao`/`Usuario`, entidades (`Atividade`, `Participacao`, `Justificativa`, `Alerta`), `Data`, `Repositorio` e o menu de console. |
| `test/unit/` | Um par `unit_Classe.h`/`.cpp` por classe concreta e o terceiro `main.cpp` para executar os unitários. |
| `test/funcional/` | Testes funcionais, feitos com `assert`. |
| `bin/` | Executáveis gerados (não vão para o repositório). |
| `.gitlab-ci.yml` | Pipeline que compila com `-Werror` e roda os testes. |


## Como compilar e executar

Requisitos: `g++` com suporte a C++14 e `make`.

| Comando | O que faz |
| --- | --- |
| `make build` | Compila a aplicação em `bin/azimute`. |
| `make run` | Compila e executa a aplicação (menu de console com os três atores). |
| `make run_func` | Compila e roda os testes funcionais. |
| `make run_unit` | Compila e roda apenas os unitários, em `bin/teste_unitario`. |
| `make all test` | Compila produto e os dois executáveis de teste; roda ambas as suítes. |
| `make clean` | Remove os executáveis gerados. |


## Testes unitários — Sprint 6

No PowerShell, dentro da pasta do Makefile, execute `mingw32-make run_unit` para os unitários ou `mingw32-make all test` para a validação completa. Os três `main.cpp` são compilados **separadamente**: um em `src/`, um em `test/funcional/` e um em `test/unit/`. No Windows os executáveis em `bin/` recebem a extensão `.exe`.

- **Por classe:** em `test/unit/`, por exemplo, `unit_Data.h` declara `unit_Data_valid(void)` e `unit_Data.cpp` testa datas válidas, anos bissextos e datas impossíveis. O método de execução da classe é `run_unit_test_Data(void)`.
- **Por método:** operadores de atribuição também têm funções próprias. Construtores e destrutores são usados no preparo e encerramento dos casos, sem testes dedicados. Sobrecargas recebem um sufixo que identifica a operação ou interface. A lógica privada é exercitada pela operação pública que a utiliza; não é preciso expor métodos privados no produto.
- **Funções globais:** a API original não expõe funções globais. Os arquivos `unit_tests.h/.cpp` mantêm o executor `run_unit_test_globals()` previsto no enunciado, vazio e sem contabilizar testes. O menu é parte da aplicação. A coleção é testada pelas operações públicas, como `add()` e `set()`, em `unit_Colecao.cpp`.
- **Execução:** o `main.cpp` de `test/unit/` inclui os cabeçalhos e chama explicitamente os 19 executores de classe e `run_unit_test_globals()`. O nome no singular segue o texto do enunciado. Cada grupo de classe imprime seu nome; qualquer `assert` que falhe interrompe a execução. O retorno normal da `main` é `0` (sucesso para o Make e para a CI).
- **Separação:** os contratos permanecem em `include/`, as implementações em `src/moduloConcre/`. A suíte usa tanto os serviços concretos quanto suas interfaces; não há fábrica nem dependência de um framework externo de testes.

## Testes funcionais

Os testes funcionais seguem os casos de uso do documento da API (cenários CT-01 e CT-02 de cada um e as alternativas dos fluxos) e usam `assert`. Se todos passarem, o programa termina com `FUNCIONAL: OK`. Se algum falhar, o programa aborta e o `assert` informa arquivo, linha, função e a mensagem do critério.

Regras de escrita dos testes:
- Chamada que altera estado (`registrar`, `record`, `remove`, `generatePendingAlerts`, `recordingTime`, `attendancePercentage`, `next` do iterador) é guardada em variável antes do `assert`. Dentro do `assert` ficam só leituras puras.
- Cada condição tem o seu `assert`, no formato `assert(condicao && "mensagem")`.
- Além do retorno (`true`/`false`), o teste confere o efeito no `Repositorio`: o que foi gravado, ou que nada foi criado.
- O arquivo faz `#undef NDEBUG` antes de incluir `<cassert>`, para que compilar com `-DNDEBUG` não desligue os testes.

Os testes estão organizados por caso de uso, na mesma ordem das issues:

| Caso de uso | Issue |
| --- | --- |
| Cadastrar usuário | #3 |
| Cadastrar atividade/evento | #4 |
| Consultar atividade/evento | #5 |
| Registrar presença, ausência ou atraso | #6 |
| Consultar histórico de participação | #7 |
| Alertar sobre justificativa pendente | #8 |

## Limites do produto

Não faz parte do escopo:

- Inteligência artificial ou rede social.

O sistema apoia a organização das informações e não substitui as decisões dos chefes escotistas e dirigentes.
