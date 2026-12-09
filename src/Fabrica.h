//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_FABRICA_H
#define TP_FABRICA_H

#include "Engenheiro.h"
#include <string>

class Maquina;

class Terreno {
private:
    char tipo = ' ';
    int quantidade = 0;

public:
    char getTipo() const { return tipo; }
    int getQuantidade() const { return quantidade; }

    void setTipo(char t) { tipo = t; }
    void setQuantidade(int q) { quantidade = q; }
};

class Fabrica {
private:
    int linhas;
    int colunas;

    Terreno* grelha;

    int instante;
    int creditos;

    struct CopiaFabrica {
        std::string nome;
        int linhas = 0;
        int colunas = 0;
        Terreno* grelha = nullptr;
        int instante = 0;
        int creditos = 0;
        Maquina** maquinas = nullptr;
        int numMaquinas = 0;
        Engenheiro** engenheiros = nullptr;
        int numEngenheiros = 0;
    };

    CopiaFabrica* copias;
    int numCopias;
    int capacidadeCopias;

    int procuraCopia(const std::string& nome) const;
    void aumentaCopias();
    void libertaCopia(CopiaFabrica& copia);

    // Arrays dinamicos geridos com new[]/delete[] (crescem por duplicacao).
    Maquina** maquinas;          // a Fabrica e dona das maquinas apontadas
    int numMaquinas;
    int capacidadeMaquinas;

    Engenheiro** engenheiros;    // a Fabrica e dona dos engenheiros apontados
    int numEngenheiros;
    int capacidadeEngenheiros;
    int proximoIdEngenheiro;

    std::string* eventos;        // resumo do ultimo instante
    int numEventos;
    int capacidadeEventos;

    void alocaMemoria(int nl, int nc);
    void libertaMemoria();
    void aumentaMaquinas();
    void aumentaEngenheiros();
    void libertaEngenheiros();
    int procuraIndiceEngenheiro(int id) const;
    void aumentaEventos();

public:
    Fabrica(int nl = 0, int nc = 0);
    ~Fabrica();

    Fabrica(const Fabrica& outra) = delete;
    Fabrica& operator=(const Fabrica& outra) = delete;

    bool carregarDeFicheiro(const std::string& nomeFicheiro);
    bool criarAleatoria(int nl, int nc);

    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }

    const Terreno* getTerreno(int l, int c) const;
    bool posicaoValida(int l, int c) const;

    // --- Tempo e creditos ---
    int getInstante() const { return instante; }
    int getCreditos() const { return creditos; }
    void avancaInstante();

    // --- Maquinas ---
    int getNumMaquinas() const { return numMaquinas; }
    Maquina* getMaquinaPorIndice(int i) const;
    Maquina* getMaquina(int l, int c) const;
    // Fica com a posse da maquina se devolver true. Falha (e o chamador mantem a
    // posse) se a posicao for invalida, for uma cratera ou ja estiver ocupada.
    bool adicionaMaquina(Maquina* m);

    // --- Engenheiros ---
    int getNumEngenheiros() const { return numEngenheiros; }
    Engenheiro* getEngenheiroPorIndice(int i) const;
    bool contratarEngenheiro(const std::string& nome, int& idCriado);
    bool atribuirEngenheiro(int id, int l, int c);
    bool despedirEngenheiro(int id);
    int contarEngenheirosNaMaquina(int l, int c) const;

    // --- Resumo do ultimo instante (painel de estado) ---
    void registaEvento(const std::string& texto);
    int getNumEventos() const { return numEventos; }
    const std::string& getEvento(int i) const { return eventos[i]; }

    bool comprarMaquina(char tipo, int l, int c, char dir);
    bool venderMaquina(int l, int c);
    bool rodarMaquina(int l, int c, char dir);

    // --- Copias em memoria (grava / recupera) ---
    bool gravaCopia(const std::string& nome);
    bool recuperaCopia(const std::string& nome);
};

#endif //TP_FABRICA_H