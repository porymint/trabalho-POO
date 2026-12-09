#ifndef TP_TERRENO_H
#define TP_TERRENO_H

#include <string>

class Terreno {
public:
    virtual ~Terreno() = default;
    virtual Terreno* clone() const = 0;

    virtual char getSimbolo() const = 0;
    virtual std::string getDescricao() const = 0;
    virtual bool podeReceberMaquina() const = 0;

    virtual bool isDeposito() const { return false; }
    virtual int getQuantidade() const { return 0; }
    virtual bool consumir(int qtd) { (void)qtd; return false; }
};

class Solo : public Terreno {
public:
    Terreno* clone() const override;
    char getSimbolo() const override;
    std::string getDescricao() const override;
    bool podeReceberMaquina() const override;
};

class Cratera : public Terreno {
public:
    Terreno* clone() const override;
    char getSimbolo() const override;
    std::string getDescricao() const override;
    bool podeReceberMaquina() const override;
};

class Deposito : public Terreno {
private:
    char simbolo;
    std::string nomeMateria;
    int quantidade;

public:
    Deposito(char simbolo, const std::string& nomeMateria, int quantidade);

    Terreno* clone() const override;
    char getSimbolo() const override;
    std::string getDescricao() const override;
    bool podeReceberMaquina() const override;

    bool isDeposito() const override { return true; }
    int getQuantidade() const override { return quantidade; }
    bool consumir(int qtd) override;
};

class DepositoFerro : public Deposito {
public:
    explicit DepositoFerro(int quantidade);
};

class DepositoSilicio : public Deposito {
public:
    explicit DepositoSilicio(int quantidade);
};

class DepositoGelo : public Deposito {
public:
    explicit DepositoGelo(int quantidade);
};

#endif
