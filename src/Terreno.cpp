#include "Terreno.h"
#include <algorithm>

Terreno* Solo::clone() const {
    return new Solo(*this);
}

char Solo::getSimbolo() const {
    return ' ';
}

std::string Solo::getDescricao() const {
    return "Solo vazio";
}

bool Solo::podeReceberMaquina() const {
    return true;
}

Terreno* Cratera::clone() const {
    return new Cratera(*this);
}

char Cratera::getSimbolo() const {
    return '#';
}

std::string Cratera::getDescricao() const {
    return "Cratera (#)";
}

bool Cratera::podeReceberMaquina() const {
    return false;
}

Deposito::Deposito(char simbolo, const std::string& nomeMateria, int quantidade)
    : simbolo(simbolo), nomeMateria(nomeMateria), quantidade(std::max(0, quantidade)) {}

Terreno* Deposito::clone() const {
    return new Deposito(*this);
}

char Deposito::getSimbolo() const {
    return quantidade > 0 ? simbolo : ' ';
}

std::string Deposito::getDescricao() const {
    if (quantidade <= 0) {
        return "Solo vazio (deposito de " + nomeMateria + " esgotado)";
    }
    return "Deposito de " + nomeMateria + " (" + simbolo + ") - Quantidade: " + std::to_string(quantidade);
}

bool Deposito::podeReceberMaquina() const {
    return true;
}

bool Deposito::consumir(int qtd) {
    if (qtd <= 0 || quantidade < qtd) {
        return false;
    }
    quantidade -= qtd;
    return true;
}

DepositoFerro::DepositoFerro(int quantidade)
    : Deposito('%', "ferro", quantidade) {}

DepositoSilicio::DepositoSilicio(int quantidade)
    : Deposito('$', "silicio", quantidade) {}

DepositoGelo::DepositoGelo(int quantidade)
    : Deposito('~', "gelo", quantidade) {}
