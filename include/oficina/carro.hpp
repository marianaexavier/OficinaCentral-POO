#pragma once

#include <string>

#include "oficina/motor.hpp"
#include "oficina/revisavel.hpp"
#include "oficina/veiculo.hpp"

namespace oficina {

// Carro e um Veiculo (base abstrata) e cumpre o contrato Revisavel (interface
// pura). Herdar das duas e seguro: a interface nao tem estado (R8).
class Carro final : public Veiculo, public Revisavel {
public:
    Carro(std::string placa, int ano, int potencia, std::string combustivel);
    ~Carro() override;

    // De Veiculo
    std::string tipo() const override;
    std::string detalhe() const override;
    double custoRevisao() const override;

    // De Revisavel
    bool precisaRevisao() const override;
    void registrarRevisao() override;

    // Registra quilometros rodados e devolve o proprio carro (como o += embutido).
    Carro& operator+=(int km);

    const Motor& motor() const;
    int kmDesdeRevisao() const;

    // Contadores (R13): moram na classe concreta.
    static int vivos();
    static int criados();

private:
    Motor motor_;  // COMPOSICAO: o motor e destruido junto com o carro
    int kmDesdeRevisao_;

    static int vivos_;
    static int criados_;
};

}  // namespace oficina
