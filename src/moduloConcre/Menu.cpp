#include "Menu.h"
#include <iostream>
#include <string>
#include <exception>
#include "../../include/IFabrica.h"

using namespace std;

// O menu so conhece a interface IFabrica; a fabrica concreta e entregue por quem chama menu().
static IFabrica* fabrica = nullptr;

// Le uma linha de texto.
/**
 * @brief Exibe uma mensagem e lê uma linha de texto do console.
 * @param pergunta Mensagem exibida antes da leitura.
 * @return Linha lida da entrada padrão, sem a quebra de linha.
 */
string texto(const char* pergunta) {
    cout << pergunta;
    string valor;
    getline(cin, valor);
    return valor;
}

// Se o usuario digitar algo invalido, devolve 0
// e quem chamou decide o que fazer 
/**
 * @brief Exibe uma mensagem, tenta ler um inteiro e descarta o restante da linha.
 * @param pergunta Mensagem exibida antes da leitura.
 * @return Inteiro obtido na leitura; se não houver conversão, pode retornar zero.
 */
int numero(const char* pergunta) {
    int valor = 0;
    cout << pergunta;
    cin >> valor;
    cin.clear();
    cin.ignore(1000, '\n'); // descarta o resto da linha
    return valor;
}

/**
 * @brief Solicita ano, mês e dia pelo console.
 * @return Objeto Data criado com os valores lidos, sem validar a data.
 */
const IData& data() {
    int ano = numero("Ano: ");
    int mes = numero("Mes: ");
    int dia = numero("Dia: ");
    return fabrica->createData(ano, mes, dia);
}

/**
 * @brief Lê os dados necessários para o cadastro de um usuário.
 * @return DadosUsuario com os valores lidos ou um objeto padrão se a opção de papel ou a seção for inválida.
 */
const IDadosUsuario& dadosUsuario() {
    string nome = texto("Nome: ");
    cout << "Data de nascimento\n";
    const IData& nascimento = data();
    string vinculo = texto("Vinculo: ");
    cout << "1 Jovem\n2 Chefe Escotista\n3 Dirigente da UEL\n";
    int opcao = numero("Papel: ");
    int secao = numero("ID da secao (0 para dirigente sem secao): ");
    if (opcao < 1 || opcao > 3 || secao < 0 || (opcao != 3 && secao == 0))
        return fabrica->createDadosUsuario();
    const string papeis[] = {"Jovem", "Chefe Escotista", "Dirigente da UEL"};
    return fabrica->createDadosUsuario(nome, nascimento, vinculo, papeis[opcao - 1], secao);
}

/**
 * @brief Lê os dados de uma atividade e solicita seu cadastro.
 * @param atividades Serviço usado para registrar a atividade.
 * @param idChefeAtividades Identificador da sessão do Chefe Escotista no serviço de atividades.
 * @return true se o cadastro for confirmado; false se for recusado ou ocorrer uma exceção capturada.
 */
bool cadastrarAtividade(IServicoAtividades& atividades, int idChefeAtividades) {
    try {
        string titulo = texto("Titulo: ");
        const IData& dia = data();
        string horario = texto("Horario HH:MM: ");
        string local = texto("Local: ");
        string tipo = texto("Tipo: ");
        string ramo = texto("Ramo: ");
        IAtividade& reuniao = fabrica->createAtividade();
        if (atividades.registrar(fabrica->createDadosAtividade(titulo, dia, horario, local, tipo, ramo), reuniao, idChefeAtividades)) {
            cout << "Atividade cadastrada. ID: " << reuniao.id() << '\n';
            return true;
        }
        cout << "Cadastro recusado. Confira os dados e a permissao do usuario.\n";
        return false;
    } catch (const exception& erro) {
        cout << "Erro: operacao cancelada (" << erro.what() << ").\n";
        return false;
    }
}

/**
 * @brief Consulta as atividades e exibe a quantidade, os identificadores, os títulos, as datas e os horários.
 * @param atividades Serviço usado para consultar as atividades.
 * @param idChefeAtividades Identificador da sessão do Chefe Escotista no serviço de atividades.
 * @return true se a listagem terminar, mesmo sem resultados; false se ocorrer uma exceção capturada.
 */
bool listarAtividades(IServicoAtividades& atividades, int idChefeAtividades) {
    try {
        IColecao<IAtividade>& lista = fabrica->createColecaoAtividade();
        atividades.query(fabrica->createFiltroAtividade(fabrica->createData(1, 1, 1), fabrica->createData(9999, 12, 31)), lista, idChefeAtividades);
        cout << lista.size() << " atividade(s)\n";
        for (IIterador<IAtividade>& i = fabrica->createIteradorAtividade(lista); i.hasNext();) {
            const IAtividade& a = i.next();
            const IData& d = a.details().date();
            cout << a.id() << " - " << a.details().title() << " - "
                 << d.day() << '/' << d.month() << '/' << d.year() << ' '
                 << a.details().startTime() << '\n';
        }
        return true;
    } catch (const exception& erro) {
        cout << "Erro: operacao cancelada (" << erro.what() << ").\n";
        return false;
    }
}

/**
 * @brief Lê e registra as marcações de presença, ausência ou atraso de uma atividade.
 * @param presenca Serviço usado para consultar os integrantes e registrar as participações.
 * @param idChefePresenca Identificador da sessão do Chefe Escotista no serviço de presença.
 * @return true se o registro for concluído; false se não houver integrantes disponíveis ou marcações, se o registro for recusado ou se ocorrer uma exceção capturada.
 */
bool registrarPresenca(IServicoPresenca& presenca, int idChefePresenca) {
    try {
        int idAtividade = numero("ID da atividade: ");
        IColecao<IUsuario>& integrantes = fabrica->createColecaoUsuario();
        if (!presenca.listMembers(idAtividade, integrantes, idChefePresenca) || integrantes.size() == 0) {
            cout << "Atividade nao encontrada, de outra secao ou sem integrantes inscritos.\n";
            return false;
        }
        const string situacoes[] = {"Presente", "Ausente", "Atraso"};
        IColecao<IParticipacao>& marcacoes = fabrica->createColecaoParticipacao();
        for (IIterador<IUsuario>& i = fabrica->createIteradorUsuario(integrantes); i.hasNext();) {
            const IUsuario& jovem = i.next();
            cout << jovem.id() << " - " << jovem.details().name() << '\n';
            int opcao = numero("1 Presente, 2 Ausente, 3 Atraso, 0 sem marcacao: ");
            if (opcao >= 1 && opcao <= 3)
                marcacoes.add(fabrica->createParticipacao(jovem.id(), situacoes[opcao - 1]));
        }
        if (marcacoes.size() == 0) {
            cout << "Nenhuma marcacao informada.\n";
            return false;
        }
        if (!presenca.record(idAtividade, marcacoes, idChefePresenca)) {
            cout << "Registro recusado: a atividade precisa ter terminado (inicio + 120 min), "
                    "nao estar cancelada e os integrantes nao podem ter registro anterior.\n";
            return false;
        }
        cout << "Presenca registrada.\n";
        int minutos;
        if (presenca.recordingTime(idAtividade, minutos, idChefePresenca))
            cout << "Tempo entre o fim da atividade e o registro: " << minutos << " min\n";
        return true;
    } catch (const exception& erro) {
        cout << "Erro: operacao cancelada (" << erro.what() << ").\n";
        return false;
    }
}

/**
 * @brief Exibe o histórico de participação e a frequência de um jovem no período informado.
 * @param presenca Serviço usado para consultar o histórico e calcular a frequência.
 * @param idDirigentePresenca Identificador da sessão do Dirigente da UEL no serviço de presença.
 * @return true se o histórico e a frequência forem exibidos; false se as datas forem inválidas, não houver registros, a consulta for recusada ou ocorrer uma exceção capturada.
 */
bool consultarHistorico(IServicoPresenca& presenca, int idDirigentePresenca) {
    try {
        int membro = numero("ID do jovem: ");
        cout << "Inicio do periodo\n";
        const IData& inicio = data();
        cout << "Fim do periodo\n";
        const IData& fim = data();
        if (!inicio.valid() || !fim.valid()) {
            cout << "Data invalida.\n";
            return false;
        }
        IFiltroHistorico& filtro = fabrica->createFiltroHistorico(inicio, fim, membro);
        IColecao<IParticipacao>& historico = fabrica->createColecaoParticipacao();
        presenca.query(filtro, historico, idDirigentePresenca);
        double percentual;
        if (!presenca.attendancePercentage(filtro, percentual, idDirigentePresenca)) {
            cout << "Sem registros no periodo ou consulta recusada.\n";
            return false;
        }
        for (IIterador<IParticipacao>& i = fabrica->createIteradorParticipacao(historico); i.hasNext();) {
            const IParticipacao& registro = i.next();
            cout << "Atividade " << registro.activityId() << ": " << registro.status() << '\n';
        }
        cout << "Frequencia: " << percentual << "%\n";
        return true;
    } catch (const exception& erro) {
        cout << "Erro: operacao cancelada (" << erro.what() << ").\n";
        return false;
    }
}

/**
 * @brief Inicializa os serviços e exibe o menu de console até a opção Sair.
 */
void menu(IFabrica& fabricaRecebida) {
    fabrica = &fabricaRecebida;
    IUsuario& dirigente = fabrica->createUsuario(1, fabrica->createDadosUsuario("Dirigente da UEL", fabrica->createData(1980, 1, 1), "UEL", "Dirigente da UEL", 0));
    ISessao& sessaoDirigente = fabrica->createSessao(dirigente);
    IUsuario& carlos = fabrica->createUsuario(2, fabrica->createDadosUsuario("Chefe Escotista", fabrica->createData(1980, 1, 1), "UEL", "Chefe Escotista", 2));
    ISessao& sessaoChefe = fabrica->createSessao(carlos);
    IServicoAtividades& atividades = fabrica->createServicoAtividades();
    int idChefeAtividades = atividades.add(sessaoChefe);
    IServicoPresenca& presenca = fabrica->createServicoPresenca();
    int idChefePresenca = presenca.add(sessaoChefe);
    int idDirigentePresenca = presenca.add(sessaoDirigente);
    IServicoUsuarios& usuarios = fabrica->createServicoUsuarios();
    int idDirigenteUsuarios = usuarios.add(sessaoDirigente);
    cout << "Azimute - cadastrar usuario.\n";
    while (true) {
        cout << "\n1 Cadastrar usuario\n2 Consultar atividades\n3 Cadastrar atividade\n4 Registrar presenca\n5 Historico e frequencia\n0 Sair\n";
        int opcao = numero("Opcao: ");
        switch (opcao) {
            case 0:
                return;
            case 1: {
                try {
                    const IDadosUsuario& dados = dadosUsuario();
                    IUsuario& ana = fabrica->createUsuario();
                    if (usuarios.registrar(dados, ana, idDirigenteUsuarios))
                        cout << "Usuario cadastrado. ID: " << ana.id() << '\n';
                    else
                        cout << "Cadastro recusado: dados invalidos.\n";
                } catch (const exception& erro) {
                    cout << "Erro: operacao cancelada (" << erro.what() << ").\n";
                }
                break;
            }
            case 2:
                listarAtividades(atividades, idChefeAtividades);
                break;
            case 3:
                cadastrarAtividade(atividades, idChefeAtividades);
                break;
            case 4:
                registrarPresenca(presenca, idChefePresenca);
                break;
            case 5:
                consultarHistorico(presenca, idDirigentePresenca);
                break;
            default:
                cout << "Opcao invalida.\n";
        }
    }
}
