# Azimute

Sistema de Gestão da Participação em Atividades da Unidade Escoteira Local (UEL).

## Sobre o projeto

O Azimute é um projeto de aplicativo móvel voltado à organização das atividades e ao acompanhamento da participação dos integrantes de uma Unidade Escoteira Local, também denominada Grupo Escoteiro.

Hoje o repositório contém a **camada de lógica de negócio** (uma API em C++ puro, sem dependência de bibliotecas gráficas) e a **camada de aplicação**, um menu de console que simula os três atores do sistema. A interface gráfica será construída sobre essa mesma API.

### Objetivo

Aumentar o engajamento dos integrantes nas reuniões, atividades e eventos da UEL e reduzir o tempo gasto pelas lideranças com o registro e a consulta de frequência.

### Quem usa o sistema

| Ator | O que faz |
| --- | --- |
| Jovem | Consulta o próprio histórico de participação e o próprio percentual de frequência. |
| Chefe Escotista | Cadastra e consulta atividades, lista os integrantes, registra presença, ausência ou atraso, consulta o histórico da própria seção e acompanha os alertas de justificativa pendente. |
| Dirigente da UEL | Cadastra usuários e consulta o histórico de qualquer Jovem. |

### Serviços previstos para o produto completo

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

## API da lógica de negócio

A API está descrita no documento "Azimute – Projeto da API". O login e o cadastro de conta ficam para o final do projeto; por isso a API não tem serviço de autenticação e identifica quem pede pela sessão (`idSessao`).

### Serviços implementados

| Serviço | Operações | Quem usa |
| --- | --- | --- |
| `ServicoUsuarios` | `registrar` | Dirigente da UEL |
| `ServicoAtividades` | `registrar`, `query` | Chefe Escotista |
| `ServicoPresenca` | `listMembers`, `record`, `recordingTime` | Chefe Escotista |
| `ServicoPresenca` | `query(FiltroHistorico)`, `attendancePercentage` | Jovem (só o próprio), Chefe (a própria seção), Dirigente (qualquer Jovem) |
| `ServicoPresenca` | `generatePendingAlerts`, `query(FiltroAlerta)` | Sistema (rotina interna) e Chefe |

### Como a API funciona

- **Sessão.** A aplicação cria uma `Sessao` para o `Usuario` e chama `servico.add(sessao)`, que devolve o `idSessao`. Cada operação recebe esse `idSessao`; o próprio serviço descobre o papel e a seção de quem pede e aplica as regras de acesso.
- **Consultas.** Há um só contrato de consulta: `query(filtro, resultado, idSessao)` e `listMembers(idAtividade, resultado, idSessao)` recebem uma coleção do chamador. Retornam `false` se o acesso for recusado, sem mexer na saída. Em uma consulta aceita, os itens encontrados são acrescentados à coleção.
- **Interfaces.** As assinaturas públicas recebem interfaces, por exemplo `IColecao<IUsuario>&`. A implementação `Colecao<IUsuario, Usuario>` guarda cópias por valor, então o resultado não depende da vida dos objetos no repositório. O cadastro continua a preencher o objeto de saída; não é preciso chamar `assign`.
- **Fábrica.** O menu não constrói objetos concretos: pede tudo à fábrica única `IFabrica` (`include/IFabrica.h`), implementada por `Fabrica` (`src/moduloConcre/Fabrica.h`). Cada `create...` devolve uma referência à interface do objeto; a fábrica é dona dos objetos e os destrói junto com ela.
- **Repositório.** Os três serviços recebem um `IRepositorio&` no construtor, e o repositório deve viver mais que os serviços. Os dados ficam em memória, no `Repositorio` (singleton), e os ids novos começam em 100. O método `addParticipation` recebe um lote para que o repositório possa garantir a gravação integral.
- **Regras do cliente.** Regras próprias de uma unidade escoteira (`Regra<T>`) podem ser plugadas com `servico.add(regra)`, sem mexer no framework.

## Estrutura do projeto

| Pasta ou arquivo | Conteúdo |
| --- | --- |
| `include/` | **Contratos públicos**: framework (`IColecao<T>`, `IIterador<T>`, `Regra<T>`, `IConsulta<T, F>` e seu alias `Consulta<T, F>`), serviços (`IServico`, `IServicoUsuarios`, `IServicoAtividades`, `IServicoPresenca`), dados e entidades (`IData`, `ISessao`, `IUsuario`, `IAtividade`, `IParticipacao`, `IAlerta`, `IJustificativa`, `IDados*`, `IFiltro*`), `IFabrica` e `IRepositorio`. |
| `src/main.cpp` | Ponto de entrada: chama `menu()`. |
| `src/moduloConcre/` | **Só classes concretas**, cada uma implementando a sua interface: `Colecao<T>`/`Iterador<T>`, serviços (`ServicoUsuarios`, `ServicoAtividades`, `ServicoPresenca`), `Servico` (base concreta das sessões), `Sessao`/`Usuario`, entidades (`Atividade`, `Participacao`, `Justificativa`, `Alerta`), `Data`, `Fabrica`, `Repositorio` e o menu de console. |
| `test/unit/` | Testes unitários, com o seu próprio `main.cpp`. |
| `test/funcional/` | Testes funcionais, com o seu próprio `main.cpp`. |
| `bin/` | Executáveis gerados (não vão para o repositório). |
| `.gitlab-ci.yml` | Pipeline que compila com `-Werror` e roda os testes. |

## Como compilar e executar

Requisitos: `g++` com suporte a C++14 e `make`. No Windows, use o MinGW e o comando `mingw32-make` no lugar de `make`; os executáveis em `bin/` recebem a extensão `.exe`.

Execute os comandos a partir da pasta onde está o `Makefile`.

### Build em um só executável

Compila a lógica de negócio e o menu juntos, em um único programa.

| Comando | O que faz |
| --- | --- |
| `make build` | Compila a aplicação em `bin/azimute`. |
| `make run` | Compila e executa a aplicação (menu de console com os três atores). |
| `make run_func` | Compila e roda os testes funcionais. |
| `make run_unit` | Compila e roda os testes unitários, em `bin/teste_unitario`. |
| `make all test` | Compila o produto e os dois executáveis de teste; roda as duas suítes. |
| `make clean` | Remove os executáveis gerados. |

### Build em camadas (DLLs)

Separa a **lógica de negócio** (`negocio.dll`) da **camada de aplicação**, o Menu (`aplicacao.dll`). O executável e os testes passam a usar essas bibliotecas em vez de compilar tudo junto.

| Comando | O que faz |
| --- | --- |
| `mingw32-make dll_negocio` | Gera só a `negocio.dll` (a lógica de negócio). |
| `mingw32-make dll_app` | Gera só a `aplicacao.dll` (o Menu). |
| `mingw32-make exe_camadas` | Gera as 2 DLLs e o `azimute.exe`. |
| `mingw32-make unit_camadas` | Gera a `negocio.dll` e o `teste_unitario.exe`. |
| `mingw32-make func_camadas` | Gera a `negocio.dll` e o `teste_funcional.exe`. |
| `mingw32-make camadas` | Gera tudo: as 2 DLLs, o `azimute.exe` e os 2 testes. |

Os testes só dependem da `negocio.dll`, pois não usam o Menu.

## Como usar

1. Compile e execute com `make run` (ou gere o `azimute.exe` com `mingw32-make exe_camadas` e abra-o).
2. O menu de console apresenta os três atores: Jovem, Chefe Escotista e Dirigente da UEL.
3. Escolha o ator e use as operações que o papel dele permite, conforme a tabela de serviços acima. Por exemplo, o Dirigente cadastra usuários, o Chefe cadastra atividades e registra a presença, e o Jovem consulta o próprio histórico e o próprio percentual de frequência.
4. Os dados ficam só em memória: ao fechar o programa, tudo o que foi cadastrado é perdido.

## Limites do produto

Não faz parte do escopo:

- Inteligência artificial ou rede social.

O sistema apoia a organização das informações e não substitui as decisões dos chefes escotistas e dirigentes.
