//
// Created by Pedro Freitas on 03/11/2026.
//

#include "MaquinasDerivadas.h"
#include "Fabrica.h"
#include "Settings.h"
#include <cstdlib>

// ---------------------------------------------------------------- Silo

Silo::Silo(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          primeiro(nullptr), ultimo(nullptr), quantidade(0),
          probabilidadePerda(Settings::PROB_PERDA_SILO) {}

Silo::Silo(const Silo& outro)
        : Maquina(outro),
          primeiro(nullptr), ultimo(nullptr), quantidade(0),
          probabilidadePerda(outro.probabilidadePerda) {
    copiaDe(outro);
}

Silo& Silo::operator=(const Silo& outro) {
    if (this != &outro) {
        Maquina::operator=(outro);
        liberta();
        probabilidadePerda = outro.probabilidadePerda;
        copiaDe(outro);
    }
    return *this;
}

Silo::~Silo() {
    liberta();
}

void Silo::acrescenta(const Item& item, int instante) {
    No* novo = new No(item, instante);
    if (ultimo == nullptr) {
        primeiro = ultimo = novo;
    } else {
        ultimo->seguinte = novo;
        ultimo = novo;
    }
    ++quantidade;
}

void Silo::removePrimeiro() {
    if (primeiro == nullptr) return;

    No* removido = primeiro;
    primeiro = primeiro->seguinte;
    if (primeiro == nullptr) ultimo = nullptr;
    delete removido;
    --quantidade;
}

void Silo::liberta() {
    while (primeiro != nullptr) {
        removePrimeiro();
    }
}

void Silo::copiaDe(const Silo& outro) {
    for (const No* n = outro.primeiro; n != nullptr; n = n->seguinte) {
        acrescenta(n->item, n->instanteEntrada);
    }
}

char Silo::getSimbolo() const { return 'S'; }

std::string Silo::getNome() const { return "Silo"; }

std::string Silo::getDescricao() const {
    std::string conteudo;
    for (const No* n = primeiro; n != nullptr; n = n->seguinte) {
        conteudo += n->item.getSimbolo();
    }

    return "Silo (S) em " + getPosicao() + ", saida: " + getDirecao() +
           ", itens: " + std::to_string(quantidade) +
           (conteudo.empty() ? "" : " [" + conteudo + "]") +
           ", prob. perda: " + std::to_string(probabilidadePerda) + "%";
}

Maquina* Silo::clone() const {
    return new Silo(*this);
}

bool Silo::aceita(const Item&) const {
    return true;
}

void Silo::recebe(const Item& item, int instante) {
    acrescenta(item, instante);
}

void Silo::atua(Fabrica& fabrica) {
    if (primeiro == nullptr) return;

    if (primeiro->instanteEntrada >= fabrica.getInstante()) return;

    if (std::rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento("silo em " + getPosicao() + " perdeu " + primeiro->item.getNome());
        removePrimeiro();
        return;
    }

    Maquina* destino = getVizinha(fabrica);
    if (destino != nullptr && destino->aceita(primeiro->item)) {
        destino->recebe(primeiro->item, fabrica.getInstante());
        removePrimeiro();
    }
}

// ---------------------------------------------------------------- Tapete (T)

Tapete::Tapete(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          temItem(false), itemAtual('.', "Vazio", 0), instanteRececao(0) {}

char Tapete::getSimbolo() const { return 'T'; }

std::string Tapete::getNome() const { return "Tapete"; }

std::string Tapete::getDescricao() const {
    return "Tapete (T) em " + getPosicao() + ", saida: " + getDirecao() +
           (temItem ? ", item: " + itemAtual.getNome() : ", livre");
}

Maquina* Tapete::clone() const {
    return new Tapete(*this);
}

bool Tapete::aceita(const Item&) const {
    return !temItem;
}

void Tapete::recebe(const Item& item, int instante) {
    itemAtual = item;
    temItem = true;
    instanteRececao = instante;
}

void Tapete::atua(Fabrica& fabrica) {
    if (!temItem) return;
    if (instanteRececao >= fabrica.getInstante()) return;

    Maquina* destino = getVizinha(fabrica);
    if (destino != nullptr && destino->aceita(itemAtual)) {
        destino->recebe(itemAtual, fabrica.getInstante());
        temItem = false;
        itemAtual = Item('.', "Vazio", 0);
    }
}

// ---------------------------------------------------------------- Processamento (P, R, O, L)

MaquinaProcessamento::MaquinaProcessamento(char simbolo, const std::string& nome, int duracao,
                                           int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          simboloTipo(simbolo), nomeTipo(nome), duracaoBase(duracao),
          temItem(false), itemAtual('.', "Vazio", 0), instanteInicio(0) {}

char MaquinaProcessamento::getSimbolo() const { return simboloTipo; }

std::string MaquinaProcessamento::getNome() const { return nomeTipo; }

std::string MaquinaProcessamento::getDescricao() const {
    return nomeTipo + " (" + simboloTipo + ") em " + getPosicao() +
           ", saida: " + getDirecao() + ", duracao base: " + std::to_string(duracaoBase) +
           (temItem ? ", a processar: " + itemAtual.getNome() : ", livre");
}

Maquina* MaquinaProcessamento::clone() const {
    return new MaquinaProcessamento(*this);
}

bool MaquinaProcessamento::aceita(const Item&) const {
    return !temItem;
}

void MaquinaProcessamento::recebe(const Item& item, int instante) {
    itemAtual = item;
    temItem = true;
    instanteInicio = instante;
}

void MaquinaProcessamento::atua(Fabrica& fabrica) {
    if (!temItem) return;

    int decorrido = fabrica.getInstante() - instanteInicio;
    if (decorrido <= 0) return;

    int numEng = fabrica.contarEngenheirosNaMaquina(getLinha(), getColuna());
    int duracaoAtual = duracaoEfetiva(duracaoBase, numEng);

    if (decorrido < duracaoAtual) return;

    Maquina* destino = getVizinha(fabrica);
    if (destino != nullptr && destino->aceita(itemAtual)) {
        destino->recebe(itemAtual, fabrica.getInstante());
        temItem = false;
        itemAtual = Item('.', "Vazio", 0);
    }
}