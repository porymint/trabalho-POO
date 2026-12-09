//
// Created by Pedro Freitas on 03/11/2026.
//

#include "MaquinasDerivadas.h"
#include "Fabrica.h"
#include "Terreno.h"
#include "Settings.h"
#include <algorithm>
#include <cstdlib>

// ---------------------------------------------------------------- Perfuradora

Perfuradora::Perfuradora(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          temItem(false),
          itemPronto(),
          instanteItemCriado(-1),
          contadorCiclo(0),
          probabilidadePerda(Settings::PROB_PERDA_PERFURADORA) {}

char Perfuradora::getSimbolo() const { return 'P'; }

std::string Perfuradora::getNome() const { return "Perfuradora"; }

int Perfuradora::getCustoCompra() const { return Settings::CUSTO_PERFURADORA; }

bool Perfuradora::melhorar(int& creditos, std::string& detalhe) {
    if (probabilidadePerda <= 0) {
        detalhe = "probabilidade de perda ja esta a 0%";
        return false;
    }
    if (creditos < Settings::MELHORIA_PERFURADORA_CUSTO) {
        detalhe = "creditos insuficientes";
        return false;
    }
    creditos -= Settings::MELHORIA_PERFURADORA_CUSTO;
    probabilidadePerda = std::max(0, probabilidadePerda - Settings::MELHORIA_PERFURADORA_DELTA);
    detalhe = "probabilidade de perda reduzida para " + std::to_string(probabilidadePerda) + "%";
    return true;
}

Maquina* Perfuradora::clone() const {
    return new Perfuradora(*this);
}

std::string Perfuradora::getDescricao() const {
    int duracao = duracaoEfetiva(Settings::TEMPO_PERFURADORA, getEngenheirosAssociados());
    return "Perfuradora (P) em " + getPosicao() + ", saida: " + getDirecao() +
           ", ciclo: " + std::to_string(contadorCiclo) + "/" + std::to_string(duracao) +
           ", item: " + (temItem ? std::string(1, itemPronto.getSimbolo()) : "nenhum") +
           ", prob. perda: " + std::to_string(probabilidadePerda) + "%";
}

bool Perfuradora::aceita(const Item&) const {
    return false;
}

void Perfuradora::recebe(const Item&, int) {}

void Perfuradora::atua(Fabrica& fabrica) {
    if (temItem) {
        if (fabrica.getInstante() > instanteItemCriado) {
            Maquina* vizinha = getVizinha(fabrica);
            if (vizinha != nullptr && vizinha->aceita(itemPronto)) {
                vizinha->recebe(itemPronto, fabrica.getInstante());
                temItem = false;
                instanteItemCriado = -1;
            }
        }
        return;
    }

    const Terreno* t = fabrica.getTerreno(getLinha(), getColuna());
    if (t == nullptr || !t->isDeposito() || t->getQuantidade() <= 0) {
        contadorCiclo = 0;
        return;
    }

    int duracao = duracaoEfetiva(Settings::TEMPO_PERFURADORA, getEngenheirosAssociados());
    ++contadorCiclo;
    if (contadorCiclo < duracao) {
        return;
    }

    contadorCiclo = 0;
    char simbDep = t->getSimbolo();
    char simbItem = (simbDep == '%') ? 'f' : (simbDep == '$') ? 'S' : 'g';
    Item extraido;
    if (!Item::porSimbolo(simbItem, extraido)) {
        return;
    }

    Terreno* tMutavel = const_cast<Terreno*>(t);
    if (!tMutavel->consumir(1)) {
        return;
    }
    if (tMutavel->getQuantidade() == 0) {
        fabrica.registaEvento("deposito esgotado em " + getPosicao());
    }

    if (std::rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento("perfuradora em " + getPosicao() + " perdeu " + extraido.getNome());
        return;
    }

    itemPronto = extraido;
    temItem = true;
    instanteItemCriado = fabrica.getInstante();
}

// ---------------------------------------------------------------- Transportador

Transportador::Transportador(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          ocupado(false),
          itemAtual(),
          instanteEntrada(-1) {}

char Transportador::getSimbolo() const {
    if (ocupado) {
        return itemAtual.getSimbolo();
    }
    switch (getDirecao()) {
        case 'c': return '^';
        case 'b': return 'v';
        case 'e': return '<';
        case 'd': return '>';
        default:  return 'T';
    }
}

std::string Transportador::getNome() const { return "Transportador"; }

int Transportador::getCustoCompra() const { return Settings::CUSTO_TRANSPORTADOR; }

bool Transportador::melhorar(int&, std::string& detalhe) {
    detalhe = "transportador nao pode ser melhorado";
    return false;
}

Maquina* Transportador::clone() const {
    return new Transportador(*this);
}

std::string Transportador::getDescricao() const {
    return "Transportador (T) em " + getPosicao() + ", saida: " + getDirecao() +
           ", item: " + (ocupado ? std::string(1, itemAtual.getSimbolo()) : "vazio");
}

bool Transportador::aceita(const Item&) const {
    return !ocupado;
}

void Transportador::recebe(const Item& item, int instante) {
    if (!ocupado) {
        itemAtual = item;
        ocupado = true;
        instanteEntrada = instante;
    }
}

void Transportador::atua(Fabrica& fabrica) {
    if (!ocupado) return;
    if (fabrica.getInstante() <= instanteEntrada) return;

    Maquina* vizinha = getVizinha(fabrica);
    if (vizinha != nullptr && vizinha->aceita(itemAtual)) {
        vizinha->recebe(itemAtual, fabrica.getInstante());
        ocupado = false;
        instanteEntrada = -1;
    }
}

// ---------------------------------------------------------------- Refinaria

Refinaria::Refinaria(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          estado(VAZIA),
          itemAtual(),
          progresso(0),
          instanteConclusao(-1) {}

char Refinaria::getSimbolo() const { return 'R'; }

std::string Refinaria::getNome() const { return "Refinaria"; }

int Refinaria::getCustoCompra() const { return Settings::CUSTO_REFINARIA; }

bool Refinaria::melhorar(int&, std::string& detalhe) {
    detalhe = "refinaria nao pode ser melhorada";
    return false;
}

Maquina* Refinaria::clone() const {
    return new Refinaria(*this);
}

std::string Refinaria::getDescricao() const {
    int duracao = duracaoEfetiva(Settings::TEMPO_REFINARIA, getEngenheirosAssociados());
    std::string estStr = (estado == VAZIA) ? "vazia" :
                         (estado == A_REFINAR) ? ("a refinar " + std::to_string(progresso) + "/" + std::to_string(duracao)) :
                         ("pronta (" + std::string(1, itemAtual.getSimbolo()) + ")");
    return "Refinaria (R) em " + getPosicao() + ", saida: " + getDirecao() + ", estado: " + estStr;
}

bool Refinaria::aceita(const Item& item) const {
    return estado == VAZIA && item.isMateriaPrima();
}

void Refinaria::recebe(const Item& item, int) {
    if (estado == VAZIA && item.isMateriaPrima()) {
        itemAtual = item;
        progresso = 0;
        estado = A_REFINAR;
    }
}

void Refinaria::atua(Fabrica& fabrica) {
    if (estado == PRONTA_ENTREGAR) {
        if (fabrica.getInstante() > instanteConclusao) {
            Maquina* vizinha = getVizinha(fabrica);
            if (vizinha != nullptr && vizinha->aceita(itemAtual)) {
                vizinha->recebe(itemAtual, fabrica.getInstante());
                estado = VAZIA;
                progresso = 0;
                instanteConclusao = -1;
            }
        }
        return;
    }

    if (estado == A_REFINAR) {
        int duracao = duracaoEfetiva(Settings::TEMPO_REFINARIA, getEngenheirosAssociados());
        ++progresso;
        if (progresso >= duracao) {
            Item refinado;
            if (itemAtual.criaItemRefinado(refinado)) {
                itemAtual = refinado;
                estado = PRONTA_ENTREGAR;
                instanteConclusao = fabrica.getInstante();
            } else {
                estado = VAZIA;
                progresso = 0;
            }
        }
    }
}

// ---------------------------------------------------------------- Oficina

Oficina::Oficina(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          estado(A_RECOLHER),
          qtdPlacasFerro(0),
          qtdSilicioPuro(0),
          qtdAgua(0),
          progresso(0),
          instanteConclusao(-1),
          melhoriaVelocidadeUsada(false) {}

char Oficina::getSimbolo() const { return 'O'; }

std::string Oficina::getNome() const { return "Oficina"; }

int Oficina::getCustoCompra() const { return Settings::CUSTO_OFICINA; }

bool Oficina::melhorar(int& creditos, std::string& detalhe) {
    if (melhoriaVelocidadeUsada) {
        detalhe = "melhoria de velocidade da oficina ja utilizada";
        return false;
    }
    if (creditos < Settings::MELHORIA_OFICINA_CUSTO) {
        detalhe = "creditos insuficientes";
        return false;
    }
    creditos -= Settings::MELHORIA_OFICINA_CUSTO;
    melhoriaVelocidadeUsada = true;
    detalhe = "duracao de producao da oficina reduzida em 1 instante";
    return true;
}

Maquina* Oficina::clone() const {
    return new Oficina(*this);
}

std::string Oficina::getDescricao() const {
    int base = Settings::TEMPO_OFICINA - (melhoriaVelocidadeUsada ? Settings::MELHORIA_OFICINA_DELTA : 0);
    int duracao = duracaoEfetiva(base, getEngenheirosAssociados());
    std::string estStr = (estado == PRONTA_ENTREGAR) ? "pronta (k)" :
                         (estado == A_PRODUZIR) ? ("a produzir " + std::to_string(progresso) + "/" + std::to_string(duracao)) :
                         ("receita [P:" + std::to_string(qtdPlacasFerro) +
                          "/2 i:" + std::to_string(qtdSilicioPuro) +
                          "/1 a:" + std::to_string(qtdAgua) + "/1]");
    return "Oficina (O) em " + getPosicao() + ", saida: " + getDirecao() + ", estado: " + estStr;
}

bool Oficina::aceita(const Item& item) const {
    if (estado != A_RECOLHER) return false;
    char s = item.getSimbolo();
    if (s == 'P') return qtdPlacasFerro < 2;
    if (s == 'i') return qtdSilicioPuro < 1;
    if (s == 'a') return qtdAgua < 1;
    return false;
}

void Oficina::recebe(const Item& item, int) {
    if (!aceita(item)) return;
    char s = item.getSimbolo();
    if (s == 'P') ++qtdPlacasFerro;
    else if (s == 'i') ++qtdSilicioPuro;
    else if (s == 'a') ++qtdAgua;

    if (qtdPlacasFerro >= 2 && qtdSilicioPuro >= 1 && qtdAgua >= 1) {
        qtdPlacasFerro -= 2;
        qtdSilicioPuro -= 1;
        qtdAgua -= 1;
        progresso = 0;
        estado = A_PRODUZIR;
    }
}

void Oficina::atua(Fabrica& fabrica) {
    if (estado == PRONTA_ENTREGAR) {
        if (fabrica.getInstante() > instanteConclusao) {
            Item kit;
            if (Item::porSimbolo('k', kit)) {
                Maquina* vizinha = getVizinha(fabrica);
                if (vizinha != nullptr && vizinha->aceita(kit)) {
                    vizinha->recebe(kit, fabrica.getInstante());
                    estado = A_RECOLHER;
                    instanteConclusao = -1;
                }
            }
        }
        return;
    }

    if (estado == A_PRODUZIR) {
        int base = Settings::TEMPO_OFICINA - (melhoriaVelocidadeUsada ? Settings::MELHORIA_OFICINA_DELTA : 0);
        int duracao = duracaoEfetiva(base, getEngenheirosAssociados());
        ++progresso;
        if (progresso >= duracao) {
            estado = PRONTA_ENTREGAR;
            instanteConclusao = fabrica.getInstante();
            progresso = 0;
        }
    }
}

// ---------------------------------------------------------------- Silo

Silo::Silo(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          itens(nullptr),
          quantidade(0),
          probabilidadePerda(Settings::PROB_PERDA_SILO) {}

Silo::Silo(const Silo& outro)
        : Maquina(outro),
          itens(nullptr),
          quantidade(0),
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

void Silo::realocarExato(Entrada* novoArray, int novaQtd) {
    delete[] itens;
    itens = novoArray;
    quantidade = novaQtd;
}

void Silo::removeIndice(int idx) {
    if (idx < 0 || idx >= quantidade) return;
    if (quantidade == 1) {
        realocarExato(nullptr, 0);
        return;
    }
    int novaQtd = quantidade - 1;
    Entrada* novo = new Entrada[novaQtd];
    int k = 0;
    for (int i = 0; i < quantidade; ++i) {
        if (i != idx) {
            novo[k++] = itens[i];
        }
    }
    realocarExato(novo, novaQtd);
}

void Silo::liberta() {
    delete[] itens;
    itens = nullptr;
    quantidade = 0;
}

void Silo::copiaDe(const Silo& outro) {
    liberta();
    if (outro.quantidade <= 0) return;
    Entrada* novo = new Entrada[outro.quantidade];
    for (int i = 0; i < outro.quantidade; ++i) {
        novo[i] = outro.itens[i];
    }
    itens = novo;
    quantidade = outro.quantidade;
}

char Silo::getSimbolo() const { return 'S'; }

std::string Silo::getNome() const { return "Silo"; }

int Silo::getCustoCompra() const { return Settings::CUSTO_SILO; }

bool Silo::melhorar(int& creditos, std::string& detalhe) {
    if (probabilidadePerda <= 0) {
        detalhe = "probabilidade de perda do silo ja esta a 0%";
        return false;
    }
    if (creditos < Settings::MELHORIA_SILO_CUSTO) {
        detalhe = "creditos insuficientes";
        return false;
    }
    creditos -= Settings::MELHORIA_SILO_CUSTO;
    probabilidadePerda = std::max(0, probabilidadePerda - Settings::MELHORIA_SILO_DELTA);
    detalhe = "probabilidade de perda do silo reduzida para " + std::to_string(probabilidadePerda) + "%";
    return true;
}

Maquina* Silo::clone() const {
    return new Silo(*this);
}

std::string Silo::getDescricao() const {
    std::string conteudo;
    for (int i = 0; i < quantidade; ++i) {
        conteudo += itens[i].item.getSimbolo();
    }
    return "Silo (S) em " + getPosicao() + ", saida: " + getDirecao() +
           ", itens: " + std::to_string(quantidade) +
           (conteudo.empty() ? "" : " [" + conteudo + "]") +
           ", prob. perda: " + std::to_string(probabilidadePerda) + "%";
}

bool Silo::aceita(const Item&) const {
    return true;
}

void Silo::recebe(const Item& item, int instante) {
    int novaQtd = quantidade + 1;
    Entrada* novo = new Entrada[novaQtd];
    for (int i = 0; i < quantidade; ++i) {
        novo[i] = itens[i];
    }
    novo[quantidade] = Entrada{item, instante};
    realocarExato(novo, novaQtd);
}

void Silo::atua(Fabrica& fabrica) {
    if (quantidade <= 0) return;

    int idxMaisAntigo = -1;
    for (int i = 0; i < quantidade; ++i) {
        if (fabrica.getInstante() > itens[i].instanteEntrada) {
            idxMaisAntigo = i;
            break;
        }
    }
    if (idxMaisAntigo == -1) return;

    if (std::rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento("silo em " + getPosicao() + " perdeu " + itens[idxMaisAntigo].item.getNome());
        removeIndice(idxMaisAntigo);
        return;
    }

    Maquina* destino = getVizinha(fabrica);
    if (destino != nullptr && destino->aceita(itens[idxMaisAntigo].item)) {
        destino->recebe(itens[idxMaisAntigo].item, fabrica.getInstante());
        removeIndice(idxMaisAntigo);
    }
}

// ---------------------------------------------------------------- Lancador

Lancador::Lancador(int linha, int coluna, char direcao)
        : Maquina(linha, coluna, direcao),
          temItem(false),
          itemAtual(),
          contadorRecarga(0),
          probabilidadePerda(Settings::PROB_PERDA_LANCADOR) {}

char Lancador::getSimbolo() const { return 'L'; }

std::string Lancador::getNome() const { return "Lancador"; }

int Lancador::getCustoCompra() const { return Settings::CUSTO_LANCADOR; }

bool Lancador::melhorar(int& creditos, std::string& detalhe) {
    if (probabilidadePerda <= 0) {
        detalhe = "probabilidade de perda do lancador ja esta a 0%";
        return false;
    }
    if (creditos < Settings::MELHORIA_LANCADOR_CUSTO) {
        detalhe = "creditos insuficientes";
        return false;
    }
    creditos -= Settings::MELHORIA_LANCADOR_CUSTO;
    probabilidadePerda = std::max(0, probabilidadePerda - Settings::MELHORIA_LANCADOR_DELTA);
    detalhe = "probabilidade de perda do lancador reduzida para " + std::to_string(probabilidadePerda) + "%";
    return true;
}

Maquina* Lancador::clone() const {
    return new Lancador(*this);
}

std::string Lancador::getDescricao() const {
    int duracao = duracaoEfetiva(Settings::TEMPO_LANCADOR, getEngenheirosAssociados());
    return "Lancador (L) em " + getPosicao() +
           ", recarga: " + std::to_string(contadorRecarga) + "/" + std::to_string(duracao) +
           ", item: " + (temItem ? std::string(1, itemAtual.getSimbolo()) : "nenhum") +
           ", prob. perda: " + std::to_string(probabilidadePerda) + "%";
}

bool Lancador::aceita(const Item&) const {
    return !temItem;
}

void Lancador::recebe(const Item& item, int) {
    if (!temItem) {
        itemAtual = item;
        temItem = true;
    }
}

void Lancador::atua(Fabrica& fabrica) {
    if (!temItem) {
        contadorRecarga = 0;
        return;
    }

    int duracao = duracaoEfetiva(Settings::TEMPO_LANCADOR, getEngenheirosAssociados());
    ++contadorRecarga;
    if (contadorRecarga < duracao) {
        return;
    }

    contadorRecarga = 0;
    temItem = false;

    if (std::rand() % 100 < probabilidadePerda) {
        fabrica.registaEvento("lancador em " + getPosicao() + " perdeu " + itemAtual.getNome());
        return;
    }

    fabrica.registaEnvioTerra(itemAtual);
    fabrica.adicionaCreditos(itemAtual.getValor());
    fabrica.registaEvento("enviado " + std::string(1, itemAtual.getSimbolo()) +
                          " (+" + std::to_string(itemAtual.getValor()) + " creditos)");
}