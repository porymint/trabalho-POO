//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_ENGENHEIRO_H
#define TP_ENGENHEIRO_H

#include <string>

class Maquina;

class Engenheiro {
private:
    int id;
    std::string nome;
    Maquina* maquinaAssociada;

public:
    Engenheiro(int id, const std::string& nome, Maquina* maquina = nullptr);

    int getId() const { return id; }
    const std::string& getNome() const { return nome; }

    Maquina* getMaquina() const { return maquinaAssociada; }
    void associar(Maquina* m);
    void desassociar();
    bool estaLivre() const { return maquinaAssociada == nullptr; }

    std::string getDescricao() const;
};

#endif

