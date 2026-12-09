#ifndef TP_SETTINGS_H
#define TP_SETTINGS_H

namespace Settings {
    constexpr int MAX_LINHAS = 26;
    constexpr int MAX_COLUNAS = 26;
    constexpr int MIN_MATERIA_DEPOSITO = 40;
    constexpr int MAX_MATERIA_DEPOSITO = 60;

    constexpr int CREDITS_INICIAIS = 1000;

    constexpr int CUSTO_MAQUINA_BASE = 50;
    constexpr int CUSTO_SILO = 120;
    constexpr int PROB_PERDA_SILO = 20;   // percentagem (0..100)

    constexpr int DURACAO_P = 4;
    constexpr int DURACAO_R = 3;
    constexpr int DURACAO_O = 3;
    constexpr int DURACAO_L = 4;

    constexpr int CUSTO_ENGENHEIRO = 50;
    constexpr int SALARIO_ENGENHEIRO = 1;
}

#endif