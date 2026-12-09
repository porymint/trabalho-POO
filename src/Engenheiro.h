//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_ENGENHEIRO_H
#define TP_ENGENHEIRO_H

#include <string>

class Engenheiro {
private:
    int id;
    std::string nome;
    bool atribuido;
    int linhaMaquina;
    int colunaMaquina;

public:
    Engenheiro(int id, const std::string& nome);

    int getId() const { return id; }
    const std::string& getNome() const { return nome; }

    bool estaAtribuido() const { return atribuido; }
    int getLinhaMaquina() const { return linhaMaquina; }
    int getColunaMaquina() const { return colunaMaquina; }

    void atribuiMaquina(int linha, int coluna);
    void libertaMaquina();
};

#endif //TP_ENGENHEIRO_H