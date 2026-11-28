#pragma once

#include <string>

#include "oficina/veiculo.hpp"

namespace oficina {

class Moto final : public Veiculo {
public:
    Moto(std::string placa, int ano, int cilindradas);
    ~Moto() override;

    std::string tipo() const override;
    std::string detalhe() const override;
    double custoRevisao() const override;

    int cilindradas() const;

    static int vivos();
    static int criados();

private:
    int cilindradas_;

    static int vivos_;
    static int criados_;
};

}  // namespace oficina
