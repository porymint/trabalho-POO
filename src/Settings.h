#ifndef TP_SETTINGS_H
#define TP_SETTINGS_H

namespace Settings {
    constexpr int MAX_LINHAS = 26;
    constexpr int MAX_COLUNAS = 26;
    constexpr int MIN_MATERIA_DEPOSITO = 40;
    constexpr int MAX_MATERIA_DEPOSITO = 60;
    constexpr int NUM_CRATERAS_INICIAIS = 3;
    constexpr int NUM_DEPOSITOS_INICIAIS = 5;

    constexpr int CREDITS_INICIAIS = 1000;
    constexpr int CUSTO_ENGENHEIRO = 50;
    constexpr int SALARIO_ENGENHEIRO = 1;

    constexpr int CUSTO_PERFURADORA = 100;
    constexpr int CUSTO_TRANSPORTADOR = 5;
    constexpr int CUSTO_REFINARIA = 150;
    constexpr int CUSTO_OFICINA = 200;
    constexpr int CUSTO_SILO = 120;
    constexpr int CUSTO_LANCADOR = 80;

    constexpr int TEMPO_PERFURADORA = 3;
    constexpr int TEMPO_REFINARIA = 4;
    constexpr int TEMPO_OFICINA = 5;
    constexpr int TEMPO_LANCADOR = 4;

    constexpr int PROB_PERDA_PERFURADORA = 40;
    constexpr int PROB_PERDA_SILO = 20;
    constexpr int PROB_PERDA_LANCADOR = 30;

    constexpr int MELHORIA_PERFURADORA_CUSTO = 15;
    constexpr int MELHORIA_PERFURADORA_DELTA = 10;

    constexpr int MELHORIA_OFICINA_CUSTO = 30;
    constexpr int MELHORIA_OFICINA_DELTA = 1;

    constexpr int MELHORIA_SILO_CUSTO = 50;
    constexpr int MELHORIA_SILO_DELTA = 5;

    constexpr int MELHORIA_LANCADOR_CUSTO = 25;
    constexpr int MELHORIA_LANCADOR_DELTA = 10;

    constexpr int VALOR_FERRO = 2;
    constexpr int VALOR_SILICIO = 3;
    constexpr int VALOR_GELO = 1;
    constexpr int VALOR_PLACA_FERRO = 8;
    constexpr int VALOR_SILICIO_PURO = 10;
    constexpr int VALOR_AGUA = 4;
    constexpr int VALOR_KIT_HABITAT = 120;
}

#endif
