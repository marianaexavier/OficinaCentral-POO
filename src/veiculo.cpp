#include "oficina/veiculo.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <utility>

namespace oficina {

Veiculo::Veiculo(std::string placa, int ano)
    : placa_(std::move(placa)), ano_(ano) {}

Veiculo::~Veiculo() = default;

const std::string& Veiculo::placa() const { return placa_; }

int Veiculo::ano() const { return ano_; }

std::string Veiculo::ficha() const {
    std::ostringstream os;
    os << tipo() << " " << placa_ << " (" << ano_ << ") | " << detalhe()
       << " | revisao R$ " << std::fixed << std::setprecision(2)
       << custoRevisao();
    return os.str();
}

std::ostream& operator<<(std::ostream& os, const Veiculo& v) {
    return os << v.ficha();
}

}  // namespace oficina