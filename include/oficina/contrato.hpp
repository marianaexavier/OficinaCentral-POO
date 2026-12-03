#pragma once

// O contrato do projeto: so static_assert. Se uma afirmacao falhar, o projeto
// nao compila. Incluido pelo main.cpp.

#include <memory>
#include <type_traits>
#include <vector>

#include "oficina/caminhao.hpp"
#include "oficina/contador_crtp.hpp"
#include "oficina/carro.hpp"
#include "oficina/moto.hpp"
#include "oficina/patio.hpp"
#include "oficina/revisavel.hpp"
#include "oficina/veiculo.hpp"

// (a) R5: a base e abstrata (tem funcoes puramente virtuais).
static_assert(std::is_abstract_v<oficina::Veiculo>,
              "Veiculo deve ser abstrata: tipo(), detalhe() e custoRevisao() sao puras");

// (b) R5: a base tem destrutor virtual.
static_assert(std::has_virtual_destructor_v<oficina::Veiculo>,
              "Veiculo deve ter destrutor virtual para destruir derivadas pela base");

// (c) R5: a base nao e copiavel (nem construcao nem atribuicao).
static_assert(!std::is_copy_constructible_v<oficina::Veiculo>,
              "Veiculo nao pode ser copiada por construcao: base polimorfica");
static_assert(!std::is_copy_assignable_v<oficina::Veiculo>,
              "Veiculo nao pode ser copiada por atribuicao: base polimorfica");

// (d) R6: a interface pura e abstrata e nao guarda dado algum: so o ponteiro
// da tabela virtual, entao o tamanho e o de um ponteiro.
static_assert(std::is_abstract_v<oficina::Revisavel>,
              "Revisavel deve ser interface pura (abstrata)");
static_assert(std::has_virtual_destructor_v<oficina::Revisavel>,
              "Revisavel deve ter destrutor virtual");
static_assert(sizeof(oficina::Revisavel) == sizeof(void*),
              "Revisavel nao pode ter nenhum membro de dado, so o vptr");

// (e) R7: as concretas nao sao abstratas e sao final.
static_assert(!std::is_abstract_v<oficina::Carro>,
              "Carro deve ser concreta: implementa todas as puras");
static_assert(std::is_final_v<oficina::Carro>, "Carro deve ser final");
static_assert(!std::is_abstract_v<oficina::Moto>,
              "Moto deve ser concreta: implementa todas as puras");
static_assert(std::is_final_v<oficina::Moto>, "Moto deve ser final");
static_assert(!std::is_abstract_v<oficina::Caminhao>,
              "Caminhao deve ser concreta: implementa todas as puras");
static_assert(std::is_final_v<oficina::Caminhao>, "Caminhao deve ser final");

// (f) R7: as concretas convertem para a base: a heranca e publica.
static_assert(std::is_convertible_v<oficina::Carro*, oficina::Veiculo*>,
              "Carro deve herdar publicamente de Veiculo");
static_assert(std::is_convertible_v<oficina::Moto*, oficina::Veiculo*>,
              "Moto deve herdar publicamente de Veiculo");
static_assert(std::is_convertible_v<oficina::Caminhao*, oficina::Veiculo*>,
              "Caminhao deve herdar publicamente de Veiculo");

// (g) R8: a classe de heranca multipla deriva das duas bases, uma afirmacao
// para cada uma, as duas publicas.
static_assert(std::is_base_of_v<oficina::Veiculo, oficina::Carro>,
              "Carro deve derivar da base abstrata Veiculo");
static_assert(std::is_base_of_v<oficina::Revisavel, oficina::Carro>,
              "Carro deve derivar da interface Revisavel");
static_assert(std::is_convertible_v<oficina::Carro*, oficina::Revisavel*>,
              "Carro deve cumprir Revisavel por heranca publica");

// (h) R9: Patio deriva do conteiner (e feito com ele), mas nao converte para
// ele (nao e um conteiner): derivacao sem substituicao.
static_assert(
    std::is_base_of_v<std::vector<std::unique_ptr<oficina::Veiculo>>,
                      oficina::Patio>,
    "Patio deve derivar do vector de veiculos: e feito com ele");
static_assert(
    !std::is_convertible_v<oficina::Patio*,
                           std::vector<std::unique_ptr<oficina::Veiculo>>*>,
    "Patio nao pode converter para o vector: a heranca deve ser privada");

// (i) T4: cada concreta herda do contador do PROPRIO tipo, e os contadores sao
// tipos distintos (se fossem o mesmo, os tres contariam juntos).
static_assert(std::is_base_of_v<oficina::contador_de_instancias<oficina::Carro>, oficina::Carro>,
              "Carro deve herdar de contador_de_instancias<Carro>");
static_assert(std::is_base_of_v<oficina::contador_de_instancias<oficina::Moto>, oficina::Moto>,
              "Moto deve herdar de contador_de_instancias<Moto>");
static_assert(std::is_base_of_v<oficina::contador_de_instancias<oficina::Caminhao>, oficina::Caminhao>,
              "Caminhao deve herdar de contador_de_instancias<Caminhao>");
static_assert(!std::is_same_v<oficina::contador_de_instancias<oficina::Carro>,
                              oficina::contador_de_instancias<oficina::Moto>>,
              "cada classe precisa do seu proprio contador");
