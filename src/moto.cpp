#include "oficina/moto.hpp"

#include <utility>

namespace oficina {

Moto::Moto(std::string placa, int ano, int cilindradas)
    : Veiculo(std::move(placa), ano), cilindradas_(cilindradas) {
}

Moto::~Moto() = default;

std::string Moto::tipo() const { return "Moto"; }

std::string Moto::detalhe() const {
    return std::to_string(cilindradas_) + "cc";
}

double Moto::custoRevisao() const {
    return 80.0 + 0.2 * static_cast<double>(cilindradas_);
}

int Moto::cilindradas() const { return cilindradas_; }

}  // namespace oficina