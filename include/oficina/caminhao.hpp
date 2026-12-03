#pragma once

#include <string>

#include "oficina/contador_crtp.hpp"
#include "oficina/veiculo.hpp"

namespace oficina {

class Caminhao final : public Veiculo, public contador_de_instancias<Caminhao> {
public:
    Caminhao(std::string placa, int ano, int capacidadeKg);
    ~Caminhao() override;

    std::string tipo() const override;
    std::string detalhe() const override;
    double custoRevisao() const override;

    int capacidadeKg() const;

private:
    int capacidadeKg_;
};

}  // namespace oficina