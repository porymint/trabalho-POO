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

// --- grava <nome> ---
std::string ComandoGrava::ajudaResumida() const {
    return "grava <nome>         grava o estado atual da simulacao";
}

std::string ComandoGrava::ajudaDetalhada() const {
    return "grava <nome>\n"
           "  nome : etiqueta do estado a gravar.\n"
           "  Guarda em memoria uma copia do estado atual da fabrica.\n";
}

bool ComandoGrava::executa(Contexto& ctx, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string nome, extra;
    if (!(iss >> nome) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    if (!ctx.getFabrica().gravaCopia(nome)) {
        std::cout << "Erro: nao foi possivel gravar a copia '" << nome << "'.\n";
        return false;
    }

    std::cout << "Copia '" << nome << "' gravada com sucesso.\n";
    return true;
}

// --- recupera <nome> ---
std::string ComandoRecupera::ajudaResumida() const {
    return "recupera <nome>      recupera um estado gravado";
}

std::string ComandoRecupera::ajudaDetalhada() const {
    return "recupera <nome>\n"
           "  nome : etiqueta do estado gravado.\n"
           "  Repoe a fabrica para o estado guardado sem apagar a copia.\n";
}

bool ComandoRecupera::executa(Contexto& ctx, const std::string& argumentos) {
    std::istringstream iss(argumentos);
    std::string nome, extra;
    if (!(iss >> nome) || (iss >> extra)) {
        std::cout << "Erro: parametros invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    if (!ctx.getFabrica().recuperaCopia(nome)) {
        std::cout << "Erro: nao foi possivel recuperar a copia '" << nome << "'.\n";
        return false;
    }

    std::cout << "Copia '" << nome << "' recuperada com sucesso.\n";
    return true;
}