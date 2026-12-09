//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_MAQUINASDERIVADAS_H
#define TP_MAQUINASDERIVADAS_H

#include "Maquina.h"

class Silo : public Maquina {
private:
    struct No {
        Item item;
        int instanteEntrada;
        No* seguinte;

        No(const Item& i, int instante) : item(i), instanteEntrada(instante), seguinte(nullptr) {}
    };

    No* primeiro;
    No* ultimo;
    int quantidade;
    int probabilidadePerda;

    void acrescenta(const Item& item, int instante);
    void removePrimeiro();
    void liberta();
    void copiaDe(const Silo& outro);

public:
    Silo(int linha, int coluna, char direcao);
    Silo(const Silo& outro);
    Silo& operator=(const Silo& outro);
    ~Silo() override;

    int getQuantidade() const { return quantidade; }

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Tapete : public Maquina {
private:
    bool temItem;
    Item itemAtual;
    int instanteRececao;

public:
    Tapete(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class MaquinaProcessamento : public Maquina {
private:
    char simboloTipo;
    std::string nomeTipo;
    int duracaoBase;
    bool temItem;
    Item itemAtual;
    int instanteInicio;

public:
    MaquinaProcessamento(char simbolo, const std::string& nome, int duracao,
                         int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

#endif //TP_MAQUINASDERIVADAS_H