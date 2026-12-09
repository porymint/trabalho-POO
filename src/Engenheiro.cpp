// Engenheiro.cpp
// Created by Pedro Freitas.
//

#include "Engenheiro.h"
#include "Maquina.h"

Engenheiro::Engenheiro(int id, const std::string& nome, Maquina* maquina)
        : id(id), nome(nome), maquinaAssociada(maquina) {}

void Engenheiro::associar(Maquina* m) {
    maquinaAssociada = m;
}

void Engenheiro::desassociar() {
    maquinaAssociada = nullptr;
}

std::string Engenheiro::getDescricao() const {
    std::string estado = "Engenheiro #" + std::to_string(id) + " (" + nome + ") - ";
    if (maquinaAssociada == nullptr) {
        estado += "Livre";
    } else {
        estado += "Associado a " + maquinaAssociada->getNome() +
                  " (" + maquinaAssociada->getSimbolo() + ") em " +
                  maquinaAssociada->getPosicao();
    }
    return estado;
}