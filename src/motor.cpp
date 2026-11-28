#include "oficina/motor.hpp"

#include <utility>

namespace oficina {

Motor::Motor(int potencia, std::string combustivel)
    : potencia_(potencia), combustivel_(std::move(combustivel)) {}

int Motor::potencia() const { return potencia_; }

const std::string& Motor::combustivel() const { return combustivel_; }

}  // namespace oficina
