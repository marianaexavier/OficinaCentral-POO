#pragma once

#include <string>

#include "oficina/veiculo.hpp"

namespace oficina {

class Caminhao final : public Veiculo {
public:
    Caminhao(std::string placa, int ano, int capacidadeKg);
    ~Caminhao() override;

    std::string tipo() const override;
    std::string detalhe() const override;
    double custoRevisao() const override;

    int capacidadeKg() const;

    static int vivos();
    static int criados();

private:
    int capacidadeKg_;

    static int vivos_;
    static int criados_;
};

}  // namespace oficina
