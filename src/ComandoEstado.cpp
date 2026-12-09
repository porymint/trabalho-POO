//
// Created by Pedro Freitas on 20/11/2026.
//
#include "ComandoEstado.h"
#include "Contexto.h"
#include "Fabrica.h"
#include "Maquina.h"
#include "Engenheiro.h"
#include <iostream>
#include <sstream>
#include <string>

std::string ComandoEstado::ajudaResumida() const {
    return "estado               apresenta o estado atual da fabrica";
}

std::string ComandoEstado::ajudaDetalhada() const {
    return "estado\n"
           "  Apresenta o instante atual, creditos, maquinas, engenheiros e o total\n"
           "  de itens enviados com sucesso para a Terra.\n"
           "  Nao recebe argumentos.\n"
           "  Exemplo: estado\n";
}

bool ComandoEstado::executa(Contexto& contexto, const std::string& argumentos) {
    const Fabrica& fabrica = contexto.getFabrica();
    std::istringstream iss(argumentos);
    std::string extra;

    if (iss >> extra) {
        std::cout << "Erro: argumentos invalidos.\n" << ajudaResumida() << "\n";
        return false;
    }

    std::cout << "=== ESTADO DA FABRICA ===\n";
    std::cout << "Instante: " << fabrica.getInstante() << "\n";
    std::cout << "Creditos: " << fabrica.getCreditos() << "\n";
    std::cout << "Dimensoes: " << fabrica.getLinhas() << "x" << fabrica.getColunas() << "\n";

    std::cout << "Maquinas ativas: " << fabrica.getNumMaquinas() << "\n";
    for (int i = 0; i < fabrica.getNumMaquinas(); ++i) {
        const Maquina* m = fabrica.getMaquinaPorIndice(i);
        if (m != nullptr) {
            std::cout << "  - " << m->getDescricao()
                      << " [eng: " << m->getEngenheirosAssociados() << "]\n";
        }
    }

    std::cout << "Engenheiros: " << fabrica.getNumEngenheiros() << "\n";
    for (int i = 0; i < fabrica.getNumEngenheiros(); ++i) {
        const Engenheiro* e = fabrica.getEngenheiroPorIndice(i);
        if (e != nullptr) {
            std::cout << "  - " << e->getDescricao() << "\n";
        }
    }

    std::cout << "Itens enviados para a Terra:\n";
    const char simbolos[7] = {'f', 'S', 'g', 'P', 'i', 'a', 'k'};
    const char* nomes[7] = {
        "Minerio de ferro (f)",
        "Silicio bruto (S)",
        "Gelo (g)",
        "Placa de ferro (P)",
        "Silicio puro (i)",
        "Agua (a)",
        "Kit de habitat (k)"
    };
    for (int i = 0; i < 7; ++i) {
        std::cout << "  " << nomes[i] << ": " << fabrica.getTotalEnviado(simbolos[i]) << "\n";
    }

    return false;
}
