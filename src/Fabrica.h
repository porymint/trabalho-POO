//
// Created by Pedro Freitas on 03/11/2026.
//

#ifndef TP_FABRICA_H
#define TP_FABRICA_H

#include "Engenheiro.h"
#include <string>
#include "Terreno.h"
#include "Item.h"

class Maquina;
class Engenheiro;

class Fabrica {
private:
    int linhas;
    int colunas;

    Terreno** grelha;

    int instante;
    int creditos;

    struct CopiaFabrica {
        std::string nome;
        int linhas = 0;
        int colunas = 0;
        Terreno** grelha = nullptr;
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

    Maquina** maquinas;
    int numMaquinas;
    int capacidadeMaquinas;

    Engenheiro** engenheiros;
    int numEngenheiros;
    int capacidadeEngenheiros;
    int proximoIdEngenheiro;

    std::string* eventos;
    int numEventos;
    int capacidadeEventos;

    int totalEnviados[7]; // f, S, g, P, i, a, k

    void alocaMemoria(int nl, int nc);
    void libertaMemoria();
    void aumentaMaquinas();
    void aumentaEngenheiros();
    void aumentaEventos();
    int indiceSimboloItem(char s) const;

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

    int getInstante() const { return instante; }
    int getCreditos() const { return creditos; }
    void adicionaCreditos(int delta) { creditos += delta; }
    void avancaInstante();

    int getNumMaquinas() const { return numMaquinas; }
    Maquina* getMaquinaPorIndice(int i) const;
    Maquina* getMaquina(int l, int c) const;
    bool adicionaMaquina(Maquina* m);

    bool comprarMaquina(char tipo, int l, int c, char dir);
    bool venderMaquina(int l, int c);
    bool rodarMaquina(int l, int c, char dir);
    bool melhorarMaquina(int l, int c, std::string& mensagem);

    int getNumEngenheiros() const { return numEngenheiros; }
    Engenheiro* getEngenheiroPorIndice(int i) const;
    Engenheiro* getEngenheiroPorId(int id) const;
    bool contratarEngenheiro(const std::string& nome, int& novoId);
    bool atribuiEngenheiro(int id, int l, int c);
    bool despedirEngenheiro(int id);

    void registaEnvioTerra(const Item& item);
    int getTotalEnviado(char simbolo) const;

    void registaEvento(const std::string& texto);
    int getNumEventos() const { return numEventos; }
    const std::string& getEvento(int i) const { return eventos[i]; }

    bool gravaCopia(const std::string& nome);
    bool recuperaCopia(const std::string& nome);
};

#endif