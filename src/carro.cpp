#include "oficina/carro.hpp"

#include <utility>

namespace oficina {

namespace {
constexpr int kLimiteKmRevisao = 10000;
}

int Carro::vivos_ = 0;
int Carro::criados_ = 0;

Carro::Carro(std::string placa, int ano, int potencia, std::string combustivel)
    : Veiculo(std::move(placa), ano),
      motor_(potencia, std::move(combustivel)),
      kmDesdeRevisao_(0) {
    ++vivos_;
    ++criados_;
}

Carro::~Carro() { --vivos_; }

std::string Carro::tipo() const { return "Carro"; }

std::string Carro::detalhe() const {
    return "motor " + std::to_string(motor_.potencia()) + "cv " +
           motor_.combustivel() + ", " + std::to_string(kmDesdeRevisao_) +
           " km desde a revisao";
}

double Carro::custoRevisao() const {
    return 150.0 + 1.5 * static_cast<double>(motor_.potencia());
}

bool Carro::precisaRevisao() const {
    return kmDesdeRevisao_ >= kLimiteKmRevisao;
}

void Carro::registrarRevisao() { kmDesdeRevisao_ = 0; }

Carro& Carro::operator+=(int km) {
    if (km > 0) {
        kmDesdeRevisao_ += km;
    }
    return *this;
}

const Motor& Carro::motor() const { return motor_; }

int Carro::kmDesdeRevisao() const { return kmDesdeRevisao_; }

int Carro::vivos() { return vivos_; }

int Carro::criados() { return criados_; }

}  // namespace oficina
