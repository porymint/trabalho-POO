//
// Created by Pedro Freitas on 04/11/2026.
//

#ifndef TP_COMANDOSENGENHEIROS_H
#define TP_COMANDOSENGENHEIROS_H

#include "Comandos.h"
#include <string>

class ComandoContrata : public Comando {
public:
    std::string getNome() const override { return "contrata"; }
    std::string ajudaResumida() const override;
    std::string ajudaDetalhada() const override;
    bool executa(Contexto& ctx, const std::string& argumentos) override;
};

class ComandoAtribui : public Comando {
public:
    std::string getNome() const override { return "atribui"; }
    std::string ajudaResumida() const override;
    std::string ajudaDetalhada() const override;
    bool executa(Contexto& ctx, const std::string& argumentos) override;
};

class ComandoDespede : public Comando {
public:
    std::string getNome() const override { return "despede"; }
    std::string ajudaResumida() const override;
    std::string ajudaDetalhada() const override;
    bool executa(Contexto& ctx, const std::string& argumentos) override;
};

#endif //TP_COMANDOSENGENHEIROS_H