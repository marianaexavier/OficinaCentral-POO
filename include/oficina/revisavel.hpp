#pragma once

namespace oficina {

// Interface pura (R6): contrato de quem pode passar por revisao periodica.
// Nao e "o que a coisa e", e "o que ela cumpre". Sem dados, so funcoes puras
// e o destrutor virtual.
class Revisavel {
public:
    virtual ~Revisavel() = default;

    virtual bool precisaRevisao() const = 0;
    virtual void registrarRevisao() = 0;
};

}  // namespace oficina