#ifndef TP_MAQUINA_H
#define TP_MAQUINA_H

#include <string>
#include "Item.h"

class Fabrica;

class Maquina {
private:
    int linha;
    int coluna;
    char direcao;
    int engenheirosAssociados;

protected:
    int duracaoEfetiva(int duracaoBase, int numEngenheiros) const;

public:
    Maquina(int linha, int coluna, char direcao);
    Maquina(const Maquina&) = default;
    Maquina& operator=(const Maquina&) = default;
    virtual ~Maquina() = default;

    int getLinha() const { return linha; }
    int getColuna() const { return coluna; }
    char getDirecao() const { return direcao; }
    void setDirecao(char d) { direcao = d; }

    int getEngenheirosAssociados() const { return engenheirosAssociados; }
    void adicionaEngenheiro() { ++engenheirosAssociados; }
    void removeEngenheiro() { if (engenheirosAssociados > 0) --engenheirosAssociados; }
    void limpaEngenheiros() { engenheirosAssociados = 0; }

    std::string getPosicao() const;
    Maquina* getVizinha(const Fabrica& fabrica) const;

    virtual char getSimbolo() const = 0;
    virtual std::string getNome() const = 0;
    virtual std::string getDescricao() const = 0;
    virtual int getCustoCompra() const = 0;
    virtual bool melhorar(int& creditos, std::string& detalhe) = 0;
    virtual Maquina* clone() const = 0;

    virtual bool aceita(const Item& item) const = 0;
    virtual void recebe(const Item& item, int instante) = 0;
    virtual void atua(Fabrica& fabrica) = 0;
};

#endif