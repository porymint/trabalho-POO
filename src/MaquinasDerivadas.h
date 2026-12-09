//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_MAQUINASDERIVADAS_H
#define TP_MAQUINASDERIVADAS_H

#include "Maquina.h"

class Perfuradora : public Maquina {
private:
    bool temItem;
    Item itemPronto;
    int instanteItemCriado;
    int contadorCiclo;
    int probabilidadePerda;

public:
    Perfuradora(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Transportador : public Maquina {
private:
    bool ocupado;
    Item itemAtual;
    int instanteEntrada;

public:
    Transportador(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Refinaria : public Maquina {
private:
    enum Estado { VAZIA, A_REFINAR, PRONTA_ENTREGAR };
    Estado estado;
    Item itemAtual;
    int progresso;
    int instanteConclusao;

public:
    Refinaria(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Oficina : public Maquina {
private:
    enum Estado { A_RECOLHER, A_PRODUZIR, PRONTA_ENTREGAR };
    Estado estado;
    int qtdPlacasFerro;
    int qtdSilicioPuro;
    int qtdAgua;
    int progresso;
    int instanteConclusao;
    bool melhoriaVelocidadeUsada;

public:
    Oficina(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Silo : public Maquina {
private:
    struct Entrada {
        Item item;
        int instanteEntrada;
    };

    Entrada* itens;
    int quantidade;
    int probabilidadePerda;

    void realocarExato(Entrada* novoArray, int novaQtd);
    void removeIndice(int idx);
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
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

class Lancador : public Maquina {
private:
    bool temItem;
    Item itemAtual;
    int contadorRecarga;
    int probabilidadePerda;

public:
    Lancador(int linha, int coluna, char direcao);

    char getSimbolo() const override;
    std::string getNome() const override;
    std::string getDescricao() const override;
    int getCustoCompra() const override;
    bool melhorar(int& creditos, std::string& detalhe) override;
    Maquina* clone() const override;

    bool aceita(const Item& item) const override;
    void recebe(const Item& item, int instante) override;
    void atua(Fabrica& fabrica) override;
};

#endif