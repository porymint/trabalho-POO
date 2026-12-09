//
// Created by Pedro Freitas on 03/11/2026.
//

#include "Item.h"
#include "Settings.h"

Item::Item(char simbolo, const std::string& nome, int valor)
    : simbolo(simbolo), nome(nome), valor(valor) {}

char Item::getSimbolo() const {
    return simbolo;
}

const std::string& Item::getNome() const {
    return nome;
}

int Item::getValor() const {
    return valor;
}

bool Item::isMateriaPrima() const {
    return simbolo == 'f' || simbolo == 'S' || simbolo == 'g';
}

bool Item::criaItemRefinado(Item& outRefinado) const {
    if (simbolo == 'f') {
        outRefinado = Item('P', "Placa de ferro", Settings::VALOR_PLACA_FERRO);
        return true;
    }
    if (simbolo == 'S') {
        outRefinado = Item('i', "Silicio puro", Settings::VALOR_SILICIO_PURO);
        return true;
    }
    if (simbolo == 'g') {
        outRefinado = Item('a', "Agua", Settings::VALOR_AGUA);
        return true;
    }
    return false;
}

bool Item::porSimbolo(char simbolo, Item& outItem) {
    switch (simbolo) {
        case 'f':
            outItem = Item('f', "Minerio de ferro", Settings::VALOR_FERRO);
            return true;
        case 'S':
            outItem = Item('S', "Silicio bruto", Settings::VALOR_SILICIO);
            return true;
        case 'g':
            outItem = Item('g', "Gelo", Settings::VALOR_GELO);
            return true;
        case 'P':
            outItem = Item('P', "Placa de ferro", Settings::VALOR_PLACA_FERRO);
            return true;
        case 'i':
            outItem = Item('i', "Silicio puro", Settings::VALOR_SILICIO_PURO);
            return true;
        case 'a':
            outItem = Item('a', "Agua", Settings::VALOR_AGUA);
            return true;
        case 'k':
            outItem = Item('k', "Kit de habitat", Settings::VALOR_KIT_HABITAT);
            return true;
        default:
            return false;
    }
}

