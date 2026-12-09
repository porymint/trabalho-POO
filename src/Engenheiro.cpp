//
// Created by Pedro Freitas.
//

#include "Engenheiro.h"

Engenheiro::Engenheiro(int id, const std::string& nome)
        : id(id),
          nome(nome),
          atribuido(false),
          linhaMaquina(-1),
          colunaMaquina(-1) {}

void Engenheiro::atribuiMaquina(int linha, int coluna) {
    atribuido = true;
    linhaMaquina = linha;
    colunaMaquina = coluna;
}

void Engenheiro::libertaMaquina() {
    atribuido = false;
    linhaMaquina = -1;
    colunaMaquina = -1;
}