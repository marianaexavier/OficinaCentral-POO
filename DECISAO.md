# Decisões de projeto

## 1. Por que a base é abstrata?

Porque não existe um veículo genérico chegando à oficina: o que chega é sempre um carro, 
uma moto ou um caminhão. Todos têm placa e ano (atributos guardados na base) e todos 
respondem aos métodos `tipo()`, `detalhe()` e `custoRevisao()`, mas cada um do seu jeito, 
e a base não tem uma resposta certa para isso. Se ela tivesse um corpo padrão, uma classe 
derivada nova que não sobrescrevesse as funções virtuais herdaria o valor sem aviso e a 
oficina iria cobrar um preço errado. Como é pura, o compilador obriga cada derivada a sobrescrita
e impede a criação de um `Veiculo` genérico.

## 2. Por que cada herança é da forma que é?

- **Pública** (`Carro`, `Moto` e `Caminhao` de `Veiculo`): os três são veículos e
  podem ser usados em qualquer lugar que espere um `Veiculo`, permitindo ao
  pátio guardar todos juntos e chamar as funções virtuais.
- **Múltipla** (`Carro` de `Veiculo` e de `Revisavel`): carro é um veículo e
  também cumpre o contrato de revisão por quilometragem, enquanto moto e caminhão não.
  `Revisavel` não tem nenhum dado, então herdar dela não traz conflito de estado.
- **Privada** (`Patio` de `std::vector<std::unique_ptr<Veiculo>>`): Ninguém de fora deve poder
  inserir no meio da fila, apagar ou trocar um veículo, apenas estacionar, ver quantos
  há e se está vazio. Reexpus com `using` apenas `empty` e `size`, que são
  consultas de estado. Deixei de expor as operações de inserção e remoção e todas as que permitem
  mexer na fila sem passar por `estaciona()`.

## 3. Quem é dono de quê?

- **`Patio`** é dono dos veículos: guarda `std::vector<std::unique_ptr<Veiculo>>`.
  Quando é destruído, cada ponteiro inteligente destrói o seu veículo pelo
  destrutor virtual da base. A posse está escrita no tipo.
- **`Carro`** é dono de `Motor`: o motor é membro por valor, não por ponteiro, logo, nasce e morre junto
  com o carro.
- Os objetos locais do `main` (seções 2 e 3) pertencem ao escopo onde foram criados e são destruídos no
  fim do bloco.

Não há `new` nem `delete` no código: os objetos são criados com
`std::make_unique` e liberados pelo `unique_ptr`.

## 4. Por que cada operador é membro ou livre?

- **`operator<<`** é livre porque o operando da esquerda é o `ostream`, que
  vem da biblioteca padrão e não é uma classe do código. Como membro, ele teria que
  estar dentro do `ostream`.
- **`operator+=`** de `Carro` é membro porque altera o objeto da esquerda (o carro
  que roda mais quilômetros) e devolve `Carro&`, o próprio objeto, como o `+=` embutido.

## Mudanças em relação ao tema da Unidade I

- Foi retirada a classe `Pessoa`: a hierarquia pedida não precisava dela, e a
  agregação não é um requisito deste trabalho.
- Foi acrescentada a classe `Caminhao`, para ter três tipos diferentes no pátio
  (R10).
- O tema deixou de ser uma oficina de bairro e passou a ser uma oficina de grande
  porte, que atende carros, motos e caminhões.

## Uso de assistente de IA

- **Assistente usado:** Claude (Anthropic).
- **Para quê:** a partir do meu código da Unidade I (`Carro`, `Motor` e `Pessoa`),
  o assistente propôs a hierarquia deste trabalho e esboçou as classes (especialmente as novas),
  o `contrato.hpp`, o `CMakeLists.txt` e o `Makefile`; ajudou com o README, e organizou este texto
  a partir das respostas que eu ditei. Eu testei, ajustei e integrei tudo no repositório.
- **O que ele errou:**
  - Acrescentou o caminhão sem ajustar o tema, que continuava "oficina de
    bairro"; reescrevi a história no README.
  - O desenho inicial tinha só duas concretas, o que não cobria os três tipos pedidos no R10;
    foi preciso acrescentar Caminhao.
  - Não lembrou de informar a retirada de `Pessoa` e o acréscimo de `Caminhao`.

---

# Unidade III

## O que o compilador disse

As três quebras foram feitas de propósito numa cópia temporária do projeto (`provas/quebras.sh`) e desfeitas: o repositório
ficou com o código certo. A saída completa está em `provas/saida_quebras.txt`.

### Quebra 1 — `Historico<Veiculo*>`

Disparou o **segundo** `static_assert` do `Historico<T>` (o do `std::is_pointer_v<T>`), com a minha frase sobre a posse ficar ambígua.

```
In file included from q1.cpp:1:
include/oficina/historico.hpp: In instantiation of 'class oficina::Historico<oficina::Veiculo*>':
q1.cpp:3:52:   required from here
include/oficina/historico.hpp:25:25: error: static assertion failed: Historico<T> nao guarda ponteiros: na Oficina quem possui veiculos e o Patio (unique_ptr); um ponteiro cru no historico deixaria a posse ambigua
   25 |     static_assert(!std::is_pointer_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~
include/oficina/historico.hpp:25:25: note: '!(bool)std::is_pointer_v<oficina::Veiculo*>' evaluates to false
```

### Quebra 2 — `if constexpr` trocado por `if` comum

O `main` instancia `Historico<double>` e `Historico<std::string>`. O ramo de texto (`e.size()`) deixou de valer para `double`,
e o ramo aritmético (`static_cast<double>(e)`) deixou de valer para `std::string`.

```
In file included from src/main.cpp:12:
include/oficina/historico.hpp: In instantiation of 'std::string oficina::Historico<T>::resumo() const [with T = double; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:103:57:   required from here
include/oficina/historico.hpp:60:29: error: request for member 'size' in 'e', which is of non-class type 'const double'
   60 |                 letras += e.size();  // nao compila para double
      |                           ~~^~~~
include/oficina/historico.hpp: In instantiation of 'std::string oficina::Historico<T>::resumo() const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>]':
src/main.cpp:105:62:   required from here
include/oficina/historico.hpp:54:25: error: invalid 'static_cast' from type 'const std::__cxx11::basic_string<char>' to type 'double'
   54 |                 soma += static_cast<double>(e);  // nao compila para std::string
      |                         ^~~~~~~~~~~~~~~~~~~~~~
```

### Quebra 3 — valor novo em `enum class recusa` sem tratar no `switch`

Acrescentei `placa_duplicada` ao enumerado e compilei antes de tratá-lo em `descrever()`:

```
src/erro.cpp: In function 'std::string_view oficina::descrever(recusa)':
src/erro.cpp:15:12: error: enumeration value 'placa_duplicada' not handled in switch [-Werror=switch]
   15 |     switch (r) {
      |            ^
cc1plus: all warnings being treated as errors
```

Com `-Werror` do portão o aviso `[-Wswitch]` vira erro (`[-Werror=switch]`). Com uma `std::string` no lugar do enum, não haveria aviso.

## As quatro perguntas novas

**5. Por que a sua classe virou um template?**
Porque o histórico de custos de revisão (números) e o histórico de ocorrências da oficina (textos) eram a mesma classe escrita
duas vezes: guardar, devolver o último, contar e resumir. Com o template `Historico<T>`, a segunda cópia não existe, e um terceiro histórico seria só mais uma linha de `using`.

**6. Qual a razão de domínio de cada restrição?**
- `!is_reference_v<T>`: o histórico guarda cópias dos eventos; uma referência apontaria para um registro que a oficina já pode ter descartado.
- `!is_pointer_v<T>`: na Oficina quem possui os veículos é o `Patio` (com `unique_ptr`); um ponteiro cru no histórico deixaria a posse ambígua e poderia sobrar apontando para um veículo destruído.
- `is_copy_constructible_v<T>`: `ultimo()` devolve uma cópia, para quem chama não mexer no registro interno; um `T` não copiável não poderia ser devolvido.

**7. Por que cada operação de erro tem a forma que tem?**
- `optional` (`ler_primeira_linha`, `Historico::ultimo`): arquivo ausente ou histórico vazio é resposta e não falha; quem chamou segue sem o valor: usa um padrão, ou diz "sem registros".
- `variant<unique_ptr<Veiculo>, recusa>` (`interpretar_cadastro`): uma linha de cadastro pode ser recusada por motivos diferentes (placa, ano ou tipo), e quem chama precisa do motivo para decidir o que mostrar ao atendente ou como corrigir a linha.
- exceção (`exigir_cadastro`, `exigir_primeira_linha`): quando quem chama *exige* o veículo ou o arquivo e não pode seguir sem ele, não há caminho a escolher; o desenrolar da pilha é a resposta. A mesma entrada ruim dá `recusa` numa função e exceção na outra, porque a forma do erro segue a promessa da assinatura.

**8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?**
`contador_de_instancias<T>` não é uma interface para ser usada por ponteiro pois ninguém faz `delete` de um `Carro` por um `contador_de_instancias<Carro>*`. Então ela não paga destrutor virtual: nem a chamada indireta, nem os 8 bytes do vptr em cada veículo. O construtor, a cópia e o destrutor são protegidos para que só uma classe derivada consiga criá-la: ninguém instancia um contador solto, e nenhum contador "sem dono" distorce o `vivos`. Vale ressaltar que `Veiculo` continua com destrutor virtual por conta própria; as duas decisões convivem.

## Uso de assistente de IA (Unidade III)

- **Assistente usado:** Claude (Anthropic).
- **Para quê:** Esboço do esqueleto de : `Historico<T>`, `contador_de_instancias<T>`, `erro.hpp/erro.cpp`, auxílio teórico nas seções 4 e 5 do `main` e no script das quebras. Eu li, testei e ajustei.
- **O que ele errou / o que eu conferi:** 
- Conferi os três erros comuns citados no enunciado: não há `concepts` de C++20 (apenas `type_traits` e `if constexpr` em C++17), toda a definição dos templates ficou nos `.hpp` sem `.cpp`, e não foi usado `std::visit` incompleto (uso `get_if`e `holds_alternative`).
  - A pasta `provas/` tinha ficado dentro de `include/oficina/` em vez da raiz do projeto, divergindo do que estava documentado no `README.md` e no `DECISAO.md`; movi a pasta para a raiz.
  - O `CMakeLists.txt` aplicava o portão de avisos só na biblioteca `oficina`, deixando as instanciações de `Historico<T>` no `main.cpp` fora do `-Werror`; passei a aplicar o portão também no `demo`.
  - Em `erro.cpp`, o cadastro de carro aceitava o campo de combustível vazio quando a linha terminava com `;`; acrescentei a verificação de campo vazio.
  - No `main.cpp`, o `catch` de `exigir_primeira_linha` mostrava apenas `e.what()` pela base; adicionei o `catch` específico de `falha_de_acesso` para exibir os dados estruturados da exceção.