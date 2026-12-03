#pragma once

#include <string>

#include "oficina/contador_crtp.hpp"
#include "oficina/veiculo.hpp"

namespace oficina {

class Moto final : public Veiculo, public contador_de_instancias<Moto> {
public:
    Moto(std::string placa, int ano, int cilindradas);
    ~Moto() override;

    std::string tipo() const override;
    std::string detalhe() const override;
    double custoRevisao() const override;

    int cilindradas() const;

private:
    int cilindradas_;
};

}