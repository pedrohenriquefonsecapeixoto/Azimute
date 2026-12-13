# Azimute

Sistema de Gestão da Participação em Atividades da Unidade Escoteira Local (UEL).

## Sobre o projeto

O Azimute é um projeto de aplicativo móvel voltado à organização das atividades e ao acompanhamento da participação dos integrantes de uma Unidade Escoteira Local, também denominada Grupo Escoteiro.

O projeto tem três camadas. O executável `Tela.exe` conecta as três por meio das fábricas e interfaces.

| Camada | Responsabilidade |
| --- | --- |
| `telas.dll` | Exibe as telas em Qt e chama as interfaces da lógica de negócio. |
| `negocio.dll` | Aplica as regras e usa a interface `IBanco` para gravar e carregar os registros. |
| `banco.dll` | Implementa a persistência em SQLite com Qt SQL. |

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
- **Fábrica.** As telas não constroem objetos concretos: pedem os objetos de negócio à fábrica `IFabrica` (`include/IFabrica.h`), implementada por `Fabrica` (`src/moduloConcre/Fabrica.h`). Cada `create...` devolve uma referência à interface do objeto; a fábrica é dona dos objetos e os destrói junto com ela. O `main` da tela obtém a fábrica com `IFabrica::createFabrica()` e entrega às telas.
- **Repositório.** Os três serviços recebem um `IRepositorio&` no construtor, e o repositório deve viver mais que os serviços. Os IDs novos começam em 100. O método `addParticipation` recebe um lote para que o repositório possa garantir a gravação integral.
- **Banco de dados.** O `Tela.exe` obtém a fábrica por `IFabricaBanco::createFabrica()`, chama `createBanco()` e entrega a referência `IBanco&` ao repositório. A fábrica concreta guarda os bancos em seu vetor e os libera antes de encerrar o Qt. O repositório carrega os dados pelas interfaces e retoma a sequência de IDs. A `banco.dll` é compilada separadamente com `mingw32-make dll_banco` e usa Qt SQL e os contratos de `banco/include`.
- **Regras do cliente.** Regras próprias de uma unidade escoteira (`IRegra<T>`) podem ser plugadas com `servico.add(regra)`, sem mexer no framework.

### Políticas da aplicação escoteira

O Dirigente da UEL escolhe a regra de tipos e o cálculo de frequência na barra de sua sessão. No cadastro, o Chefe digita o tipo com a inicial maiúscula. A regra **Sem acampamento** aceita Reunião, Atividade e Evento. **Com acampamento** também aceita Acampamento. A aplicação inicia com acampamento permitido e frequência padrão. As escolhas valem até encerrar o programa.

Em `tela/Source/sessao_gui.cpp`, as classes `RegraSemAcampamento` e `RegraComAcampamento` herdam de `IRegra<IDadosAtividade>`. Cada classe implementa sua validação em `allows`. A sessão entrega ao serviço a regra escolhida pelo Dirigente por referência à interface. Ao cadastrar uma atividade, o serviço do framework chama `allows(dados)` nessa regra.

No mesmo arquivo, `FrequenciaTolerante` e `FrequenciaRigorosa` implementam `ICalculoFrequencia` dentro do namespace anônimo. No cálculo padrão, um atraso vale uma presença. No rigoroso, vale meia presença. A fábrica cria o serviço com `createServicoPresenca()`. O serviço já conta presença e atraso integralmente. A aplicação instala seu cálculo tolerante com `setCalculo(tolerante)` e usa o mesmo método quando o Dirigente troca o cálculo. As telas acessam a lógica de negócio pelos contratos públicos.

## Estrutura do projeto

| Pasta ou arquivo | Conteúdo |
| --- | --- |
| `include/` | **Contratos públicos**: framework (`IColecao<T>`, `IIterador<T>`, `IRegra<T>`, `IConsulta<T, F>`), serviços (`IServico`, `IServicoUsuarios`, `IServicoAtividades`, `IServicoPresenca`), dados e entidades (`IData`, `ISessao`, `IUsuario`, `IAtividade`, `IParticipacao`, `IAlerta`, `IJustificativa`, `IDados*`, `IFiltro*`), `IFabrica` e `IRepositorio`. |
| `src/moduloConcre/` | **Só classes concretas** da lógica de negócio, cada uma implementando a sua interface: `Colecao<T>`/`Iterador<T>`, serviços, `Servico`, `Sessao`/`Usuario`, entidades, `Data`, `Fabrica` e `Repositorio`. Vira a `negocio.dll`. |
| `banco/include/` e `banco/src/` | Interfaces da persistência e implementação SQLite da `banco.dll`. |
| `tela/Source/` | Código das telas em Qt. O executável usa `main.cpp` e `aplicacao.cpp` para iniciar as três camadas. |
| `tela/Include/` | Cabeçalhos das telas. |
| `tela/UI/` | Arquivos `.ui` do Qt Designer. |
| `tela/CMakeLists.txt` | Receita de compilação das telas (chamada pelo `Makefile`). |
| `test/unit/` | Testes unitários, com o seu próprio `main.cpp`. |
| `test/funcional/` | Testes funcionais, com o seu próprio `main.cpp`. |
| `test/banco/` | Testes funcionais da DLL do banco com arquivos SQLite temporários. |
| `test/gui/` | Testes de aceitação da interface com QTest. |
| `bin/` | Executáveis e DLLs geradas (não vão para o repositório). |
| `Makefile` | Todos os comandos de compilação. |
| `.gitlab-ci.yml` | Pipeline que compila com `-Werror` e roda os testes. |

## Como compilar e executar

Requisitos (Windows): Qt 6.11.2 com o kit **MinGW 64 bits** instalado em `C:/Qt` (ele traz o compilador, o CMake e o Qt). Use o comando `mingw32-make`; se o Qt estiver em outro lugar, passe o caminho, por exemplo `mingw32-make run QT_ROOT=D:/Qt`.

Execute os comandos na pasta onde está o `Makefile`.

### Abrir a tela

| Comando | O que faz |
| --- | --- |
| `mingw32-make run` | Compila tudo e abre a tela. O comando já aponta para o Qt, então não precisa copiar as DLLs do Qt. |
| `mingw32-make build` | Só compila (gera `negocio.dll`, `telas.dll`, `banco.dll` e `Tela.exe` em `bin/`). |

### Abrir a tela sem recompilar no Windows

O comando `runExec` abre o `bin/Tela.exe` já compilado. Basta ter o `mingw32-make` disponível no terminal. Não é preciso instalar o Qt.

1. Na primeira execução, extraia o conteúdo de `bin/dependencias-bin.zip` diretamente em `bin/`. As DLLs e as pastas `platforms/` e `sqldrivers/` devem ficar ao lado de `Tela.exe`.
2. Na raiz do projeto, onde está o `Makefile`, execute `mingw32-make runExec`.

### Gerar cada parte

| Comando | O que faz |
| --- | --- |
| `mingw32-make dll_negocio` | Gera só a `negocio.dll` (a lógica de negócio). |
| `mingw32-make dll_banco` | Gera a `banco.dll` com Qt SQL. |
| `mingw32-make dll_telas` | Gera só a `telas.dll`. Não precisa da `negocio.dll`. |
| `mingw32-make implantar` | Prepara a pasta `bin/` para abrir o `Tela.exe` com **duplo clique**: compila, copia as DLLs do MinGW e do Qt (com o `windeployqt`) e cria a pasta `platforms/`, que o Qt exige. Depois é só copiar a pasta `bin/` inteira para outro computador. |

### Testes

Os testes de negócio, funcionais e unitários, fornecem suas próprias regras e estratégias aos serviços e podem ser compilados sem o Qt. Os testes de aceitação usam Qt Test e as DLLs do projeto.

| Comando | O que faz |
| --- | --- |
| `mingw32-make test_banco` | Roda os três testes funcionais do SQLite usando a fábrica da `banco.dll`. |
| `mingw32-make test_gui` | Compila e roda a suíte de aceitação da GUI, incluindo o cadastro de um jovem pelo Dirigente e a consulta do cadastro após reabrir a aplicação em outro processo. |
| `mingw32-make test` | Compila e roda as duas suítes (funcional e unitária). |
| `mingw32-make run_func` | Compila e roda os testes funcionais. |
| `mingw32-make run_unit` | Compila e roda os testes unitários. |
| `mingw32-make build_func` / `build_unit` | Só compila os testes, sem executar. |
| `mingw32-make all` | Compila os dois executáveis de teste, sem executar. |
| `mingw32-make unit_camadas` / `func_camadas` | Só compila os testes usando a `negocio.dll` (gera a DLL antes, se precisar), sem rodar. |
| `mingw32-make camadas` | Gera a `negocio.dll`, compila os dois testes usando a DLL e **roda os dois**. |
| `mingw32-make clean` | Remove os executáveis de teste. |

Os testes de persistência criam uma pasta temporária e usam `AZIMUTE_ARQUIVO_BANCO` para indicar o arquivo SQLite de cada execução. O teste de banco confere os campos e vínculos após reabrir, a reversão de um lote inválido e a limpeza. O teste de GUI usa a mesma função de inicialização do `Tela.exe` nas duas etapas.

No Linux (sem as telas), `make build` gera só a lógica de negócio e `make test` roda os testes.

## Como usar

1. Rode `mingw32-make run`. A tela principal abre com a lista de eventos e atividades.
2. As telas permitem cadastrar e consultar atividades, listar usuários, registrar presença, justificar faltas, ver o histórico de participação e os alertas, conforme a tabela de serviços acima.
3. O arquivo `bin/azimute.db` guarda usuários, atividades com seus inscritos, presenças, justificativas com motivo e estado, e alertas. A aplicação o cria na primeira abertura e acrescenta as tabelas novas quando abre um banco da versão que gravava só usuários. O histórico e a frequência são calculados a partir dos registros carregados.

## Limites do produto

Não faz parte do escopo:

- Inteligência artificial ou rede social.

O sistema apoia a organização das informações e não substitui as decisões dos chefes escotistas e dirigentes.
