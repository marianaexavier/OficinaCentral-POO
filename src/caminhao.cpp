#include "oficina/caminhao.hpp"

#include <utility>

namespace oficina {

Caminhao::Caminhao(std::string placa, int ano, int capacidadeKg)
    : Veiculo(std::move(placa), ano), capacidadeKg_(capacidadeKg) {
}

Caminhao::~Caminhao() = default;

std::string Caminhao::tipo() const { return "Caminhao"; }

std::string Caminhao::detalhe() const {
    return "carga " + std::to_string(capacidadeKg_) + "kg";
}

double Caminhao::custoRevisao() const {
    return 300.0 + 0.05 * static_cast<double>(capacidadeKg_);
}

int Caminhao::capacidadeKg() const { return capacidadeKg_; }

}  // namespace oficina
