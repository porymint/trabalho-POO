//
// Created by Pedro Freitas on 03/11/2026.
//

#include "Fabrica.h"
#include "Settings.h"
#include "Maquina.h"
#include "MaquinasDerivadas.h"
#include "Engenheiro.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

namespace {
    Maquina* criaMaquinaPorTipo(char tipo, int l, int c, char dir) {
        switch (tipo) {
            case 'P': return new Perfuradora(l, c, dir);
            case 'T': return new Transportador(l, c, dir);
            case 'R': return new Refinaria(l, c, dir);
            case 'O': return new Oficina(l, c, dir);
            case 'S': return new Silo(l, c, dir);
            case 'L': return new Lancador(l, c, dir);
            default:  return nullptr;
        }
    }

    int custoPorTipo(char tipo) {
        switch (tipo) {
            case 'P': return Settings::CUSTO_PERFURADORA;
            case 'T': return Settings::CUSTO_TRANSPORTADOR;
            case 'R': return Settings::CUSTO_REFINARIA;
            case 'O': return Settings::CUSTO_OFICINA;
            case 'S': return Settings::CUSTO_SILO;
            case 'L': return Settings::CUSTO_LANCADOR;
            default:  return -1;
        }
    }
}

int Fabrica::indiceSimboloItem(char s) const {
    switch (s) {
        case 'f': return 0;
        case 'S': return 1;
        case 'g': return 2;
        case 'P': return 3;
        case 'i': return 4;
        case 'a': return 5;
        case 'k': return 6;
        default:  return -1;
    }
}

void Fabrica::alocaMemoria(int nl, int nc) {
    linhas = nl;
    colunas = nc;
    if (linhas > 0 && colunas > 0) {
        int total = linhas * colunas;
        grelha = new Terreno*[total];
        for (int i = 0; i < total; ++i) {
            grelha[i] = new Solo();
        }
    } else {
        grelha = nullptr;
    }
}

void Fabrica::libertaMemoria() {
    if (grelha != nullptr) {
        int total = linhas * colunas;
        for (int i = 0; i < total; ++i) {
            delete grelha[i];
        }
        delete[] grelha;
        grelha = nullptr;
    }
    linhas = 0;
    colunas = 0;
}

void Fabrica::aumentaMaquinas() {
    int novaCapacidade = (capacidadeMaquinas == 0) ? 8 : capacidadeMaquinas * 2;
    Maquina** novo = new Maquina*[novaCapacidade];
    for (int i = 0; i < numMaquinas; ++i) {
        novo[i] = maquinas[i];
    }
    delete[] maquinas;
    maquinas = novo;
    capacidadeMaquinas = novaCapacidade;
}

void Fabrica::aumentaEngenheiros() {
    int novaCapacidade = (capacidadeEngenheiros == 0) ? 4 : capacidadeEngenheiros * 2;
    Engenheiro** novo = new Engenheiro*[novaCapacidade];
    for (int i = 0; i < numEngenheiros; ++i) {
        novo[i] = engenheiros[i];
    }
    delete[] engenheiros;
    engenheiros = novo;
    capacidadeEngenheiros = novaCapacidade;
}

void Fabrica::aumentaEventos() {
    int novaCapacidade = (capacidadeEventos == 0) ? 8 : capacidadeEventos * 2;
    string* novo = new string[novaCapacidade];
    for (int i = 0; i < numEventos; ++i) {
        novo[i] = eventos[i];
    }
    delete[] eventos;
    eventos = novo;
    capacidadeEventos = novaCapacidade;
}

Fabrica::Fabrica(int nl, int nc)
    : linhas(0), colunas(0), grelha(nullptr),
      instante(0), creditos(Settings::CREDITS_INICIAIS),
      maquinas(nullptr), numMaquinas(0), capacidadeMaquinas(0),
      engenheiros(nullptr), numEngenheiros(0), capacidadeEngenheiros(0), proximoIdEngenheiro(1),
      eventos(nullptr), numEventos(0), capacidadeEventos(0) {
    for (int i = 0; i < 7; ++i) totalEnviados[i] = 0;
    alocaMemoria(nl, nc);
    srand(static_cast<unsigned int>(time(nullptr)));
}

Fabrica::~Fabrica() {
    for (int i = 0; i < numMaquinas; ++i) {
        delete maquinas[i];
    }
    delete[] maquinas;

    for (int i = 0; i < numEngenheiros; ++i) {
        delete engenheiros[i];
    }
    delete[] engenheiros;

    delete[] eventos;
    libertaMemoria();
}

bool Fabrica::posicaoValida(int l, int c) const {
    return l >= 0 && l < linhas && c >= 0 && c < colunas;
}

const Terreno* Fabrica::getTerreno(int l, int c) const {
    if (posicaoValida(l, c) && grelha != nullptr) {
        return grelha[(l * colunas) + c];
    }
    return nullptr;
}

bool Fabrica::criarAleatoria(int nl, int nc) {
    if (nl > Settings::MAX_LINHAS || nc > Settings::MAX_COLUNAS || nl <= 0 || nc <= 0) {
        return false;
    }

    for (int i = 0; i < numMaquinas; ++i) delete maquinas[i];
    numMaquinas = 0;

    for (int i = 0; i < numEngenheiros; ++i) delete engenheiros[i];
    numEngenheiros = 0;
    proximoIdEngenheiro = 1;

    for (int i = 0; i < 7; ++i) totalEnviados[i] = 0;
    numEventos = 0;
    instante = 0;
    creditos = Settings::CREDITS_INICIAIS;

    libertaMemoria();
    alocaMemoria(nl, nc);

    int totalPos = nl * nc;
    int craterasColocadas = 0;
    while (craterasColocadas < Settings::NUM_CRATERAS_INICIAIS && craterasColocadas < totalPos) {
        int pos = rand() % totalPos;
        if (dynamic_cast<Solo*>(grelha[pos]) != nullptr) {
            delete grelha[pos];
            grelha[pos] = new Cratera();
            ++craterasColocadas;
        }
    }

    int depositosColocados = 0;
    while (depositosColocados < Settings::NUM_DEPOSITOS_INICIAIS && depositosColocados < totalPos) {
        int pos = rand() % totalPos;
        if (dynamic_cast<Solo*>(grelha[pos]) != nullptr) {
            int qtd = Settings::MIN_MATERIA_DEPOSITO +
                      (rand() % (Settings::MAX_MATERIA_DEPOSITO - Settings::MIN_MATERIA_DEPOSITO + 1));
            int tipoRand = rand() % 3;
            delete grelha[pos];
            if (tipoRand == 0) grelha[pos] = new DepositoFerro(qtd);
            else if (tipoRand == 1) grelha[pos] = new DepositoSilicio(qtd);
            else grelha[pos] = new DepositoGelo(qtd);
            ++depositosColocados;
        }
    }

    return true;
}

bool Fabrica::carregarDeFicheiro(const string& nomeFicheiro) {
    ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        return false;
    }

    int nl = 0, nc = 0;
    if (!(ficheiro >> nl >> nc)) {
        return false;
    }

    if (nl <= 0 || nc <= 0 || nl > Settings::MAX_LINHAS || nc > Settings::MAX_COLUNAS) {
        return false;
    }

    string linha;
    getline(ficheiro, linha);

    int total = nl * nc;
    Terreno** novaGrelha = new Terreno*[total];
    for (int i = 0; i < total; ++i) novaGrelha[i] = nullptr;

    for (int i = 0; i < nl; ++i) {
        if (!getline(ficheiro, linha)) {
            for (int k = 0; k < total; ++k) delete novaGrelha[k];
            delete[] novaGrelha;
            return false;
        }

        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        if (static_cast<int>(linha.size()) != nc) {
            for (int k = 0; k < total; ++k) delete novaGrelha[k];
            delete[] novaGrelha;
            return false;
        }

        for (int j = 0; j < nc; ++j) {
            char ch = linha[j];
            int idx = (i * nc) + j;

            if (ch == ' ' || ch == '.') {
                novaGrelha[idx] = new Solo();
            } else if (ch == '#') {
                novaGrelha[idx] = new Cratera();
            } else if (ch == '%' || ch == '$' || ch == '~') {
                int qtd = Settings::MIN_MATERIA_DEPOSITO +
                          (rand() % (Settings::MAX_MATERIA_DEPOSITO - Settings::MIN_MATERIA_DEPOSITO + 1));
                if (ch == '%') novaGrelha[idx] = new DepositoFerro(qtd);
                else if (ch == '$') novaGrelha[idx] = new DepositoSilicio(qtd);
                else novaGrelha[idx] = new DepositoGelo(qtd);
            } else {
                for (int k = 0; k < total; ++k) delete novaGrelha[k];
                delete[] novaGrelha;
                return false;
            }
        }
    }

    for (int i = 0; i < numMaquinas; ++i) delete maquinas[i];
    numMaquinas = 0;

    for (int i = 0; i < numEngenheiros; ++i) delete engenheiros[i];
    numEngenheiros = 0;
    proximoIdEngenheiro = 1;

    for (int i = 0; i < 7; ++i) totalEnviados[i] = 0;
    numEventos = 0;
    instante = 0;
    creditos = Settings::CREDITS_INICIAIS;

    libertaMemoria();
    linhas = nl;
    colunas = nc;
    grelha = novaGrelha;

    return true;
}

Maquina* Fabrica::getMaquinaPorIndice(int i) const {
    if (i < 0 || i >= numMaquinas) return nullptr;
    return maquinas[i];
}

Maquina* Fabrica::getMaquina(int l, int c) const {
    for (int i = 0; i < numMaquinas; ++i) {
        if (maquinas[i]->getLinha() == l && maquinas[i]->getColuna() == c) {
            return maquinas[i];
        }
    }
    return nullptr;
}

bool Fabrica::adicionaMaquina(Maquina* m) {
    if (m == nullptr) return false;

    const Terreno* t = getTerreno(m->getLinha(), m->getColuna());
    if (t == nullptr || !t->podeReceberMaquina()) return false;
    if (getMaquina(m->getLinha(), m->getColuna()) != nullptr) return false;

    if (numMaquinas == capacidadeMaquinas) aumentaMaquinas();
    maquinas[numMaquinas++] = m;
    return true;
}

bool Fabrica::comprarMaquina(char tipo, int l, int c, char dir) {
    if (!posicaoValida(l, c)) return false;

    const Terreno* t = getTerreno(l, c);
    if (t == nullptr || !t->podeReceberMaquina() || getMaquina(l, c) != nullptr) {
        return false;
    }

    if (dir != 'c' && dir != 'b' && dir != 'e' && dir != 'd') {
        return false;
    }

    int custo = custoPorTipo(tipo);
    if (custo < 0 || creditos < custo) {
        return false;
    }

    Maquina* nova = criaMaquinaPorTipo(tipo, l, c, dir);
    if (nova == nullptr) return false;

    creditos -= custo;
    if (!adicionaMaquina(nova)) {
        creditos += custo;
        delete nova;
        return false;
    }

    return true;
}

bool Fabrica::venderMaquina(int l, int c) {
    Maquina* m = getMaquina(l, c);
    if (m == nullptr) return false;

    for (int i = 0; i < numEngenheiros; ++i) {
        if (engenheiros[i]->getMaquina() == m) {
            engenheiros[i]->desassociar();
        }
    }
    m->limpaEngenheiros();

    creditos += m->getCustoCompra() / 2;

    for (int i = 0; i < numMaquinas; ++i) {
        if (maquinas[i] == m) {
            for (int j = i; j < numMaquinas - 1; ++j) {
                maquinas[j] = maquinas[j + 1];
            }
            --numMaquinas;
            break;
        }
    }

    delete m;
    return true;
}

bool Fabrica::rodarMaquina(int l, int c, char dir) {
    Maquina* m = getMaquina(l, c);
    if (m == nullptr) return false;
    m->setDirecao(dir);
    return true;
}

bool Fabrica::melhorarMaquina(int l, int c, string& mensagem) {
    Maquina* m = getMaquina(l, c);
    if (m == nullptr) {
        mensagem = "nao existe maquina nessa posicao";
        return false;
    }
    return m->melhorar(creditos, mensagem);
}

Engenheiro* Fabrica::getEngenheiroPorIndice(int i) const {
    if (i < 0 || i >= numEngenheiros) return nullptr;
    return engenheiros[i];
}

Engenheiro* Fabrica::getEngenheiroPorId(int id) const {
    for (int i = 0; i < numEngenheiros; ++i) {
        if (engenheiros[i]->getId() == id) {
            return engenheiros[i];
        }
    }
    return nullptr;
}

bool Fabrica::contratarEngenheiro(const string& nome, int& novoId) {
    if (nome.empty() || creditos < Settings::CUSTO_ENGENHEIRO) {
        return false;
    }
    creditos -= Settings::CUSTO_ENGENHEIRO;
    if (numEngenheiros == capacidadeEngenheiros) aumentaEngenheiros();
    novoId = proximoIdEngenheiro++;
    engenheiros[numEngenheiros++] = new Engenheiro(novoId, nome, nullptr);
    return true;
}

bool Fabrica::atribuiEngenheiro(int id, int l, int c) {
    Engenheiro* eng = getEngenheiroPorId(id);
    Maquina* dest = getMaquina(l, c);
    if (eng == nullptr || dest == nullptr) return false;

    Maquina* anterior = eng->getMaquina();
    if (anterior == dest) return true;

    if (anterior != nullptr) {
        anterior->removeEngenheiro();
    }
    eng->associar(dest);
    dest->adicionaEngenheiro();
    return true;
}

bool Fabrica::despedirEngenheiro(int id) {
    for (int i = 0; i < numEngenheiros; ++i) {
        if (engenheiros[i]->getId() == id) {
            Engenheiro* eng = engenheiros[i];
            if (eng->getMaquina() != nullptr) {
                eng->getMaquina()->removeEngenheiro();
            }
            for (int j = i; j < numEngenheiros - 1; ++j) {
                engenheiros[j] = engenheiros[j + 1];
            }
            --numEngenheiros;
            delete eng;
            return true;
        }
    }
    return false;
}

void Fabrica::registaEnvioTerra(const Item& item) {
    int idx = indiceSimboloItem(item.getSimbolo());
    if (idx >= 0 && idx < 7) {
        ++totalEnviados[idx];
    }
}

int Fabrica::getTotalEnviado(char simbolo) const {
    int idx = indiceSimboloItem(simbolo);
    if (idx >= 0 && idx < 7) {
        return totalEnviados[idx];
    }
    return 0;
}

void Fabrica::registaEvento(const string& texto) {
    if (numEventos == capacidadeEventos) aumentaEventos();
    eventos[numEventos++] = texto;
}

void Fabrica::avancaInstante() {
    ++instante;
    numEventos = 0;

    for (int i = 0; i < numMaquinas; ++i) {
        maquinas[i]->atua(*this);
    }

    if (numEngenheiros > 0) {
        int salarios = numEngenheiros * Settings::SALARIO_ENGENHEIRO;
        creditos -= salarios;
        if (creditos <= 0) {
            for (int i = 0; i < numEngenheiros; ++i) {
                if (engenheiros[i]->getMaquina() != nullptr) {
                    engenheiros[i]->getMaquina()->removeEngenheiro();
                }
                delete engenheiros[i];
            }
            numEngenheiros = 0;
            registaEvento("creditos <= 0: engenheiros abandonaram a fabrica");
        }
    }
}
