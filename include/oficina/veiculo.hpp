#pragma once

#include <iosfwd>
#include <string>

namespace oficina {

// Base abstrata: todo veiculo da oficina tem placa e ano, mas dizer "que tipo
// de veiculo e", "o que o distingue" e "quanto custa a revisao" depende de cada
// tipo concreto. Por isso essas tres operacoes sao puramente virtuais.
class Veiculo {
public:
    Veiculo(std::string placa, int ano);

    // Base polimorfica nao se copia por valor (R5).
    Veiculo(const Veiculo&) = delete;
    Veiculo& operator=(const Veiculo&) = delete;

    virtual ~Veiculo();

    // Operacoes que nao fazem sentido na base: cada derivada responde a sua.
    virtual std::string tipo() const = 0;
    virtual std::string detalhe() const = 0;
    virtual double custoRevisao() const = 0;

    // Moldura (R11): nao virtual. Monta o texto chamando as puras; nenhuma
    // derivada a reescreve.
    std::string ficha() const;

    const std::string& placa() const;
    int ano() const;

private:
    std::string placa_;
    int ano_;
};

// Operador de saida (R12): funcao livre, porque o operando da esquerda e o
// ostream, que nao e uma classe nossa. Imprime a ficha do veiculo.
std::ostream& operator<<(std::ostream& os, const Veiculo& v);

}  // namespace oficina
