#include "oficina/moto.hpp"

#include <utility>

namespace oficina {

int Moto::vivos_ = 0;
int Moto::criados_ = 0;

Moto::Moto(std::string placa, int ano, int cilindradas)
    : Veiculo(std::move(placa), ano), cilindradas_(cilindradas) {
    ++vivos_;
    ++criados_;
}

Moto::~Moto() { --vivos_; }

std::string Moto::tipo() const { return "Moto"; }

std::string Moto::detalhe() const {
    return std::to_string(cilindradas_) + "cc";
}

double Moto::custoRevisao() const {
    return 80.0 + 0.2 * static_cast<double>(cilindradas_);
}

int Moto::cilindradas() const { return cilindradas_; }

int Moto::vivos() { return vivos_; }

int Moto::criados() { return criados_; }

}  // namespace oficina
