//
// Created by Pedro Freitas on 04/11/2026.
//

#include "ComandosEngenheiros.h"
#include "Contexto.h"
#include "Fabrica.h"
#include <iostream>
#include <sstream>

namespace {
    bool parseCoordenadas(const std::string& lc, int& linha, int& coluna) {
        if (lc.size() != 2) return false;
        char cLinha = lc[0];
        char cColuna = lc[1];
        if (cLinha < 'a' || cLinha > 'z' || cColuna < 'a' || cColuna > 'z') {
            return false;
        }
        linha = cLinha - 'a';
        coluna = cColuna - 'a';
        return true;
    }
}

std::string ComandoContrata::ajudaResumida() const {
    return "contrata <nome> - Contrata um engenheiro livre (custa creditos).";
}

std::string ComandoContrata::ajudaDetalhada() const {
    return "Sintaxe: contrata <nome>\n"
           "Parametros: <nome> - nome do engenheiro (pode repetir-se).\n"
           "Efeito: Cria um engenheiro livre com ID unico automatico.\n"
           "Falha: Parametros invalidos ou creditos insuficientes.\n"
           "Exemplo: contrata joaquim";
}

bool ComandoContrata::executa(Contexto& ctx, const std::string& argumentos) {
    std::size_t inicio = argumentos.find_first_not_of(" \t");
    if (inicio == std::string::npos) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    std::size_t fim = argumentos.find_last_not_of(" \t");
    std::string nomeEng = argumentos.substr(inicio, fim - inicio + 1);

    Fabrica& fab = ctx.getFabrica();
    int idCriado = -1;
    if (!fab.contratarEngenheiro(nomeEng, idCriado)) {
        std::cout << "Erro: nao foi possivel contratar o engenheiro '" << nomeEng
                  << "' (creditos insuficientes).\n";
        return false;
    }

    std::cout << "Engenheiro '" << nomeEng << "' contratado com ID " << idCriado << ".\n";
    return true;
}

std::string ComandoAtribui::ajudaResumida() const {
    return "atribui <id> <lc> - Associa o engenheiro <id> a maquina em <lc>.";
}

std::string ComandoAtribui::ajudaDetalhada() const {
    return "Sintaxe: atribui <id> <lc>\n"
           "Parametros: <id> - inteiro do engenheiro; <lc> - duas letras (linha e coluna).\n"
           "Efeito: Associa o engenheiro a maquina na posicao <lc>, removendo associacao anterior se existir.\n"
           "Falha: Parametros invalidos, ID inexistente, coordenada fora dos limites ou sem maquina.\n"
           "Exemplo: atribui 2 hr";
}

bool ComandoAtribui::executa(Contexto& ctx, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    int id = 0;
    std::string lc, extra;
    if (!(iss >> id) || !(iss >> lc) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    int linha = -1, coluna = -1;
    if (!parseCoordenadas(lc, linha, coluna)) {
        std::cout << "Erro: coordenada '" << lc << "' invalida.\n";
        return false;
    }

    Fabrica& fab = ctx.getFabrica();
    if (!fab.atribuirEngenheiro(id, linha, coluna)) {
        std::cout << "Erro: nao foi possivel atribuir o engenheiro " << id
                  << " a posicao '" << lc << "'.\n";
        return false;
    }

    std::cout << "Engenheiro " << id << " atribuido a '" << lc << "'.\n";
    return true;
}

std::string ComandoDespede::ajudaResumida() const {
    return "despede <id> - Remove o engenheiro <id> da fabrica.";
}

std::string ComandoDespede::ajudaDetalhada() const {
    return "Sintaxe: despede <id>\n"
           "Parametros: <id> - inteiro identificador do engenheiro.\n"
           "Efeito: Envia o engenheiro para a Terra; deixa de pertencer a fabrica e de receber salario.\n"
           "Falha: Parametros invalidos ou ID inexistente.\n"
           "Exemplo: despede 2";
}

bool ComandoDespede::executa(Contexto& ctx, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    int id = 0;
    std::string extra;
    if (!(iss >> id) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    Fabrica& fab = ctx.getFabrica();
    if (!fab.despedirEngenheiro(id)) {
        std::cout << "Erro: nao existe nenhum engenheiro com o ID " << id << ".\n";
        return false;
    }

    std::cout << "Engenheiro " << id << " despedido.\n";
    return true;
}