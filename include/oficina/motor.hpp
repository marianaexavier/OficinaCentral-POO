#pragma once

#include <string>

namespace oficina {

// Motor de um carro. Existe por composicao: nasce e morre junto com o Carro
// que o contem (e membro dele, nao ponteiro).
class Motor {
public:
    Motor(int potencia, std::string combustivel);

    int potencia() const;
    const std::string& combustivel() const;

private:
    int potencia_;
    std::string combustivel_;
};

}  // namespace oficina
