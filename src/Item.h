//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_ITEM_H
#define TP_ITEM_H

#include <string>

class Item {
private:
    char simbolo;
    std::string nome;
    int valor;

public:
    Item(char simbolo = '?', const std::string& nome = "", int valor = 0);

    char getSimbolo() const;
    const std::string& getNome() const;
    int getValor() const;

    bool isMateriaPrima() const;
    bool criaItemRefinado(Item& outRefinado) const;

    static bool porSimbolo(char simbolo, Item& outItem);
};

#endif
