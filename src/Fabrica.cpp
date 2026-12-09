//
// Created by Pedro Freitas on 03/11/2026.
//
#include "Fabrica.h"
#include "Settings.h"
#include "Maquina.h"
#include "MaquinasDerivadas.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

namespace {
    int custoPorTipo(char tipo) {
        switch (tipo) {
            case 'S': return Settings::CUSTO_SILO;
            case 'P':
            case 'T':
            case 'R':
            case 'O':
            case 'L': return Settings::CUSTO_MAQUINA_BASE;
            default:  return -1;
        }
    }

    Maquina* criaMaquinaPorTipo(char tipo, int l, int c, char dir, int& custoOut) {
        custoOut = custoPorTipo(tipo);
        if (custoOut < 0) return nullptr;

        switch (tipo) {
            case 'S':
                return new Silo(l, c, dir);
            case 'T':
                return new Tapete(l, c, dir);
            case 'P':
                return new MaquinaProcessamento('P', "Processadora P", Settings::DURACAO_P, l, c, dir);
            case 'R':
                return new MaquinaProcessamento('R', "Refinadora R", Settings::DURACAO_R, l, c, dir);
            case 'O':
                return new MaquinaProcessamento('O', "Oxidadora O", Settings::DURACAO_O, l, c, dir);
            case 'L':
                return new MaquinaProcessamento('L', "Liga L", Settings::DURACAO_L, l, c, dir);
            default:
                return nullptr;
        }
    }
}

void Fabrica::alocaMemoria(int nl, int nc) {
    linhas = nl;
    colunas = nc;
    if (linhas > 0 && colunas > 0) {
        grelha = new Terreno[linhas * colunas];
    } else {
        grelha = nullptr;
    }
}

void Fabrica::libertaMemoria() {
    if (grelha != nullptr) {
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
    int novaCap = (capacidadeEngenheiros == 0) ? 4 : capacidadeEngenheiros * 2;
    Engenheiro** novo = new Engenheiro*[novaCap];
    for (int i = 0; i < numEngenheiros; ++i) {
        novo[i] = engenheiros[i];
    }
    delete[] engenheiros;
    engenheiros = novo;
    capacidadeEngenheiros = novaCap;
}

void Fabrica::libertaEngenheiros() {
    if (engenheiros != nullptr) {
        for (int i = 0; i < numEngenheiros; ++i) {
            delete engenheiros[i];
        }
        delete[] engenheiros;
        engenheiros = nullptr;
    }
    numEngenheiros = 0;
    capacidadeEngenheiros = 0;
}

int Fabrica::procuraIndiceEngenheiro(int id) const {
    for (int i = 0; i < numEngenheiros; ++i) {
        if (engenheiros[i] != nullptr && engenheiros[i]->getId() == id) {
            return i;
        }
    }
    return -1;
}

void Fabrica::aumentaEventos() {
    int novaCapacidade = (capacidadeEventos == 0) ? 8 : capacidadeEventos * 2;
    std::string* novo = new std::string[novaCapacidade];
    for (int i = 0; i < numEventos; ++i) {
        novo[i] = eventos[i];
    }
    delete[] eventos;
    eventos = novo;
    capacidadeEventos = novaCapacidade;
}

int Fabrica::procuraCopia(const std::string& nome) const {
    for (int i = 0; i < numCopias; ++i) {
        if (copias[i].nome == nome) {
            return i;
        }
    }
    return -1;
}

void Fabrica::aumentaCopias() {
    int novaCap = (capacidadeCopias == 0) ? 4 : capacidadeCopias * 2;
    CopiaFabrica* novo = new CopiaFabrica[novaCap];
    for (int i = 0; i < numCopias; ++i) {
        novo[i] = copias[i];
    }
    delete[] copias;
    copias = novo;
    capacidadeCopias = novaCap;
}

void Fabrica::libertaCopia(CopiaFabrica& copia) {
    delete[] copia.grelha;
    copia.grelha = nullptr;

    if (copia.maquinas != nullptr) {
        for (int i = 0; i < copia.numMaquinas; ++i) {
            delete copia.maquinas[i];
        }
        delete[] copia.maquinas;
        copia.maquinas = nullptr;
    }

    if (copia.engenheiros != nullptr) {
        for (int i = 0; i < copia.numEngenheiros; ++i) {
            delete copia.engenheiros[i];
        }
        delete[] copia.engenheiros;
        copia.engenheiros = nullptr;
    }

    copia.numEngenheiros = 0;
    copia.numMaquinas = 0;
    copia.linhas = 0;
    copia.colunas = 0;
}

Fabrica::Fabrica(int nl, int nc)
        : linhas(0), colunas(0), grelha(nullptr),
          instante(0), creditos(Settings::CREDITS_INICIAIS),
          maquinas(nullptr), numMaquinas(0), capacidadeMaquinas(0),
          engenheiros(nullptr), numEngenheiros(0), capacidadeEngenheiros(0),
          proximoIdEngenheiro(1),
          eventos(nullptr), numEventos(0), capacidadeEventos(0),
          copias(nullptr), numCopias(0), capacidadeCopias(0) {
    alocaMemoria(nl, nc);
    srand(static_cast<unsigned int>(time(nullptr)));
}

Fabrica::~Fabrica() {
    for (int i = 0; i < numMaquinas; ++i) {
        delete maquinas[i];
    }
    delete[] maquinas;
    delete[] eventos;

    if (copias != nullptr) {
        for (int i = 0; i < numCopias; ++i) {
            libertaCopia(copias[i]);
        }
        delete[] copias;
        copias = nullptr;
    }

    libertaEngenheiros();
    libertaMemoria();
}

bool Fabrica::posicaoValida(int l, int c) const {
    return l >= 0 && l < linhas && c >= 0 && c < colunas;
}

const Terreno* Fabrica::getTerreno(int l, int c) const {
    if (posicaoValida(l, c) && grelha != nullptr) {
        int indice = (l * colunas) + c;
        return &grelha[indice];
    }
    return nullptr;
}

bool Fabrica::criarAleatoria(int nl, int nc) {
    if (nl > Settings::MAX_LINHAS || nc > Settings::MAX_COLUNAS || nl <= 0 || nc <= 0) {
        return false;
    }

    for (int i = 0; i < numMaquinas; ++i) {
        delete maquinas[i];
    }
    numMaquinas = 0;
    numEventos = 0;
    instante = 0;
    creditos = Settings::CREDITS_INICIAIS;

    libertaMemoria();
    alocaMemoria(nl, nc);

    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            int indice = (i * colunas) + j;
            int chance = rand() % 100;

            if (chance < 5) {
                grelha[indice].setTipo('#');
                grelha[indice].setQuantidade(0);
            } else if (chance < 15) {
                grelha[indice].setTipo('%');
                int quantidade = Settings::MIN_MATERIA_DEPOSITO +
                                 rand() % (Settings::MAX_MATERIA_DEPOSITO - Settings::MIN_MATERIA_DEPOSITO + 1);
                grelha[indice].setQuantidade(quantidade);
            } else {
                grelha[indice].setTipo('.');
                grelha[indice].setQuantidade(0);
            }
        }
    }
    return true;
}

bool Fabrica::carregarDeFicheiro(const std::string& nomeFicheiro) {
    std::ifstream ficheiro(nomeFicheiro);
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

    std::string linha;
    std::getline(ficheiro, linha);

    Terreno* novaGrelha = new Terreno[nl * nc];

    for (int i = 0; i < nl; ++i) {
        if (!std::getline(ficheiro, linha)) {
            delete[] novaGrelha;
            return false;
        }

        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        if (static_cast<int>(linha.size()) != nc) {
            delete[] novaGrelha;
            return false;
        }

        for (int j = 0; j < nc; ++j) {
            char ch = linha[j];
            int idx = (i * nc) + j;

            if (ch == ' ' || ch == '.') {
                novaGrelha[idx].setTipo('.');
                novaGrelha[idx].setQuantidade(0);
            } else if (ch == '#') {
                novaGrelha[idx].setTipo('#');
                novaGrelha[idx].setQuantidade(0);
            } else if (ch == '%' || ch == '$' || ch == '~') {
                novaGrelha[idx].setTipo(ch);
                int qtd = Settings::MIN_MATERIA_DEPOSITO +
                          (std::rand() % (Settings::MAX_MATERIA_DEPOSITO - Settings::MIN_MATERIA_DEPOSITO + 1));
                novaGrelha[idx].setQuantidade(qtd);
            } else {
                delete[] novaGrelha;
                return false;
            }
        }
    }

    for (int i = 0; i < numMaquinas; ++i) {
        delete maquinas[i];
    }
    numMaquinas = 0;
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
        if (maquinas[i] != nullptr &&
            maquinas[i]->getLinha() == l &&
            maquinas[i]->getColuna() == c) {
            return maquinas[i];
        }
    }
    return nullptr;
}

Engenheiro* Fabrica::getEngenheiroPorIndice(int i) const {
    if (i < 0 || i >= numEngenheiros) return nullptr;
    return engenheiros[i];
}

bool Fabrica::contratarEngenheiro(const std::string& nome, int& idCriado) {
    if (nome.empty() || creditos < Settings::CUSTO_ENGENHEIRO) {
        return false;
    }

    if (numEngenheiros == capacidadeEngenheiros) {
        aumentaEngenheiros();
    }

    creditos -= Settings::CUSTO_ENGENHEIRO;
    idCriado = proximoIdEngenheiro++;
    engenheiros[numEngenheiros++] = new Engenheiro(idCriado, nome);
    return true;
}

bool Fabrica::atribuirEngenheiro(int id, int l, int c) {
    int idx = procuraIndiceEngenheiro(id);
    if (idx == -1) {
        return false;
    }

    if (!posicaoValida(l, c) || getMaquina(l, c) == nullptr) {
        return false;
    }

    engenheiros[idx]->atribuiMaquina(l, c);
    return true;
}

bool Fabrica::despedirEngenheiro(int id) {
    int idx = procuraIndiceEngenheiro(id);
    if (idx == -1) {
        return false;
    }

    delete engenheiros[idx];
    for (int i = idx; i < numEngenheiros - 1; ++i) {
        engenheiros[i] = engenheiros[i + 1];
    }
    --numEngenheiros;
    return true;
}

int Fabrica::contarEngenheirosNaMaquina(int l, int c) const {
    int total = 0;
    for (int i = 0; i < numEngenheiros; ++i) {
        Engenheiro* eng = engenheiros[i];
        if (eng != nullptr && eng->estaAtribuido() &&
            eng->getLinhaMaquina() == l && eng->getColunaMaquina() == c) {
            ++total;
        }
    }
    return total;
}

bool Fabrica::adicionaMaquina(Maquina* m) {
    if (m == nullptr) return false;

    const Terreno* t = getTerreno(m->getLinha(), m->getColuna());
    if (t == nullptr || t->getTipo() == '#') return false;
    if (getMaquina(m->getLinha(), m->getColuna()) != nullptr) return false;

    if (numMaquinas == capacidadeMaquinas) aumentaMaquinas();
    maquinas[numMaquinas++] = m;
    return true;
}

bool Fabrica::comprarMaquina(char tipo, int l, int c, char dir) {
    if (!posicaoValida(l, c)) {
        return false;
    }

    const Terreno* t = getTerreno(l, c);
    if (t == nullptr || t->getTipo() == '#' || getMaquina(l, c) != nullptr) {
        return false;
    }

    if (dir != 'c' && dir != 'b' && dir != 'e' && dir != 'd') {
        return false;
    }

    int custo = 0;
    Maquina* nova = criaMaquinaPorTipo(tipo, l, c, dir, custo);
    if (nova == nullptr || custo < 0 || creditos < custo) {
        delete nova;
        return false;
    }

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
    if (m == nullptr) {
        return false;
    }

    int custo = custoPorTipo(m->getSimbolo());
    if (custo > 0) {
        creditos += custo / 2;
    }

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

    for (int i = 0; i < numEngenheiros; ++i) {
        Engenheiro* eng = engenheiros[i];
        if (eng != nullptr && eng->estaAtribuido() &&
            eng->getLinhaMaquina() == l && eng->getColunaMaquina() == c) {
            eng->libertaMaquina();
        }
    }

    return true;
}

bool Fabrica::rodarMaquina(int l, int c, char dir) {
    Maquina* m = getMaquina(l, c);
    if (m == nullptr) {
        return false;
    }
    m->setDirecao(dir);
    return true;
}

void Fabrica::registaEvento(const std::string& texto) {
    if (numEventos == capacidadeEventos) aumentaEventos();
    eventos[numEventos++] = texto;
}

bool Fabrica::gravaCopia(const std::string& nome) {
    if (nome.empty() || grelha == nullptr || linhas <= 0 || colunas <= 0) {
        return false;
    }

    CopiaFabrica nova;
    nova.nome = nome;
    nova.linhas = linhas;
    nova.colunas = colunas;
    nova.instante = instante;
    nova.creditos = creditos;

    nova.grelha = new Terreno[linhas * colunas];
    for (int i = 0; i < linhas * colunas; ++i) {
        nova.grelha[i] = grelha[i];
    }

    nova.numMaquinas = numMaquinas;
    if (numMaquinas > 0) {
        nova.maquinas = new Maquina*[numMaquinas];
        for (int i = 0; i < numMaquinas; ++i) {
            nova.maquinas[i] = (maquinas[i] != nullptr) ? maquinas[i]->clone() : nullptr;
        }
    }

    nova.numEngenheiros = numEngenheiros;
    if (numEngenheiros > 0) {
        nova.engenheiros = new Engenheiro*[numEngenheiros];
        for (int i = 0; i < numEngenheiros; ++i) {
            nova.engenheiros[i] = new Engenheiro(engenheiros[i]->getId(), engenheiros[i]->getNome());
        }
    }

    int idx = procuraCopia(nome);
    if (idx != -1) {
        libertaCopia(copias[idx]);
        copias[idx] = nova;
    } else {
        if (numCopias == capacidadeCopias) {
            aumentaCopias();
        }
        copias[numCopias++] = nova;
    }

    return true;
}

bool Fabrica::recuperaCopia(const std::string& nome) {
    int idx = procuraCopia(nome);
    if (idx == -1 || copias[idx].grelha == nullptr) {
        return false;
    }

    const CopiaFabrica& origem = copias[idx];

    Terreno* grelhaRestaurada = new Terreno[origem.linhas * origem.colunas];
    for (int i = 0; i < origem.linhas * origem.colunas; ++i) {
        grelhaRestaurada[i] = origem.grelha[i];
    }

    Maquina** maquinasRestauradas = nullptr;
    if (origem.numMaquinas > 0) {
        maquinasRestauradas = new Maquina*[origem.numMaquinas];
        for (int i = 0; i < origem.numMaquinas; ++i) {
            maquinasRestauradas[i] = (origem.maquinas[i] != nullptr)
                                     ? origem.maquinas[i]->clone()
                                     : nullptr;
        }
    }

    Engenheiro** engenheirosRestaurados = nullptr;
    if (origem.numEngenheiros > 0) {
        engenheirosRestaurados = new Engenheiro*[origem.numEngenheiros];
        for (int i = 0; i < origem.numEngenheiros; ++i) {
            Engenheiro* eng = new Engenheiro(origem.engenheiros[i]->getId(), origem.engenheiros[i]->getNome());
            eng->libertaMaquina();
            engenheirosRestaurados[i] = eng;
        }
    }

    for (int i = 0; i < numMaquinas; ++i) {
        delete maquinas[i];
    }
    delete[] maquinas;
    libertaEngenheiros();
    libertaMemoria();

    linhas = origem.linhas;
    colunas = origem.colunas;
    grelha = grelhaRestaurada;
    instante = origem.instante;
    creditos = origem.creditos;
    maquinas = maquinasRestauradas;
    numMaquinas = origem.numMaquinas;
    capacidadeMaquinas = origem.numMaquinas;
    engenheiros = engenheirosRestaurados;
    numEngenheiros = origem.numEngenheiros;
    capacidadeEngenheiros = origem.numEngenheiros;
    numEventos = 0;

    return true;
}

void Fabrica::avancaInstante() {
    ++instante;
    numEventos = 0;

    for (int i = 0; i < numMaquinas; ++i) {
        if (maquinas[i] != nullptr) {
            maquinas[i]->atua(*this);
        }
    }

    if (numEngenheiros > 0) {
        creditos -= numEngenheiros * Settings::SALARIO_ENGENHEIRO;
        if (creditos <= 0) {
            libertaEngenheiros();
            registaEvento("Creditos <= 0: engenheiros abandonaram a fabrica");
        }
    }
}