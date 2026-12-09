//
// Created by Pedro Freitas on 20/11/2026.
//
#include "ComandosValidacaoFinal.h"
#include "Contexto.h"
#include "Fabrica.h"
#include "Engenheiro.h"
#include "Maquina.h"
#include <iostream>
#include <sstream>
#include <cctype>

namespace {
    bool posValidaSintaxe(const std::string& token) {
        if (token.size() != 2) return false;
        char a = static_cast<char>(std::tolower(static_cast<unsigned char>(token[0])));
        char b = static_cast<char>(std::tolower(static_cast<unsigned char>(token[1])));
        return (a >= 'a' && a <= 'z') && (b >= 'a' && b <= 'z');
    }
}

// --- melhora <pos> ---
std::string ComandoMelhora::ajudaResumida() const {
    return "melhora <pos>        melhora uma maquina na posicao indicada";
}

std::string ComandoMelhora::ajudaDetalhada() const {
    return "melhora <pos>\n"
           "  pos : posicao em duas letras (ex.: aa).\n"
           "  Aplica a melhoria disponivel da maquina (se aplicavel e houver creditos).\n"
           "  Exemplo: melhora hi\n";
}

bool ComandoMelhora::executa(Contexto& contexto, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string pos, extra;
    if (!(iss >> pos) || (iss >> extra) || !posValidaSintaxe(pos)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    int l = static_cast<char>(std::tolower(static_cast<unsigned char>(pos[0]))) - 'a';
    int c = static_cast<char>(std::tolower(static_cast<unsigned char>(pos[1]))) - 'a';
    Fabrica& fabrica = contexto.getFabrica();

    std::string detalhe;
    if (!fabrica.melhorarMaquina(l, c, detalhe)) {
        std::cout << "Erro ao melhorar em '" << pos << "': " << detalhe << ".\n";
        return false;
    }

    std::cout << "Melhoria aplicada em '" << pos << "': " << detalhe
              << " (creditos: " << fabrica.getCreditos() << ").\n";
    return true;
}

// --- contrata <nome> ---
std::string ComandoContrata::ajudaResumida() const {
    return "contrata <nome>      contrata um engenheiro com o nome indicado";
}

std::string ComandoContrata::ajudaDetalhada() const {
    return "contrata <nome>\n"
           "  nome : nome do engenheiro.\n"
           "  Contrata um engenheiro livre (custo em Settings) e atribui um ID unico.\n"
           "  Exemplo: contrata joaquim\n";
}

bool ComandoContrata::executa(Contexto& contexto, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string nome;
    if (!(iss >> nome)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    std::string resto;
    if (std::getline(iss, resto)) {
        nome += resto;
    }

    Fabrica& fabrica = contexto.getFabrica();
    int novoId = -1;
    if (!fabrica.contratarEngenheiro(nome, novoId)) {
        std::cout << "Erro: nao foi possivel contratar engenheiro (creditos insuficientes ou nome invalido).\n";
        return false;
    }

    std::cout << "Engenheiro #" << novoId << " (" << nome << ") contratado (creditos: "
              << fabrica.getCreditos() << ").\n";
    return true;
}

// --- atribui <id> <pos> ---
std::string ComandoAtribui::ajudaResumida() const {
    return "atribui <id> <pos>   atribui o engenheiro <id> a maquina em <pos>";
}

std::string ComandoAtribui::ajudaDetalhada() const {
    return "atribui <id> <pos>\n"
           "  id  : numero identificador inteiro do engenheiro.\n"
           "  pos : posicao da maquina em duas letras (ex.: hr).\n"
           "  Exemplo: atribui 2 hr\n";
}

bool ComandoAtribui::executa(Contexto& contexto, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    int id = 0;
    std::string pos, extra;
    if (!(iss >> id) || !(iss >> pos) || (iss >> extra) || !posValidaSintaxe(pos)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    int l = static_cast<char>(std::tolower(static_cast<unsigned char>(pos[0]))) - 'a';
    int c = static_cast<char>(std::tolower(static_cast<unsigned char>(pos[1]))) - 'a';
    Fabrica& fabrica = contexto.getFabrica();

    if (!fabrica.atribuiEngenheiro(id, l, c)) {
        std::cout << "Erro: nao foi possivel atribuir o engenheiro #" << id << " a '" << pos << "'.\n";
        return false;
    }

    std::cout << "Engenheiro #" << id << " atribuido a '" << pos << "'.\n";
    return true;
}

// --- despede <id> ---
std::string ComandoDespede::ajudaResumida() const {
    return "despede <id>         despede o engenheiro com o id indicado";
}

std::string ComandoDespede::ajudaDetalhada() const {
    return "despede <id>\n"
           "  id : numero identificador inteiro do engenheiro.\n"
           "  Remove o engenheiro da fabrica.\n"
           "  Exemplo: despede 2\n";
}

bool ComandoDespede::executa(Contexto& contexto, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    int id = 0;
    std::string extra;
    if (!(iss >> id) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    Fabrica& fabrica = contexto.getFabrica();
    if (!fabrica.despedirEngenheiro(id)) {
        std::cout << "Erro: nao existe engenheiro com o id " << id << ".\n";
        return false;
    }

    std::cout << "Engenheiro #" << id << " despedido.\n";
    return true;
}

// --- grava <nome> ---
std::string ComandoGrava::ajudaResumida() const {
    return "grava <nome>         grava o estado atual da simulacao";
}

std::string ComandoGrava::ajudaDetalhada() const {
    return "grava <nome>\n"
           "  nome : etiqueta do estado a gravar.\n"
           "  Valida parametros (execucao completa na entrega final).\n";
}

bool ComandoGrava::executa(Contexto&, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string nome, extra;
    if (!(iss >> nome) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }
    std::cout << "Comando 'grava' validado para '" << nome << "' (execucao completa na entrega final).\n";
    return false;
}

// --- recupera <nome> ---
std::string ComandoRecupera::ajudaResumida() const {
    return "recupera <nome>      recupera um estado gravado";
}

std::string ComandoRecupera::ajudaDetalhada() const {
    return "recupera <nome>\n"
           "  nome : etiqueta do estado gravado.\n"
           "  Valida parametros (execucao completa na entrega final).\n";
}

bool ComandoRecupera::executa(Contexto&, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string nome, extra;
    if (!(iss >> nome) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }
    std::cout << "Comando 'recupera' validado para '" << nome << "' (execucao completa na entrega final).\n";
    return false;
}
